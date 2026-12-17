/* X1DAIDAI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the window: OPT_WIDESCREEN_352 at 352, the PC widened by its pad (WIDE_WIN_X0, WIDE_WIN_X1, WIDE_CX) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CB28 ((s32 (*)())FN1ST(0x0600CB28))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_CCD4 ((s32 (*)())FN1ST(0x0600CCD4))
#define s1st_E5EC ((s32 (*)())FN1ST(0x0600E5EC))
#define s1st_FAE8 ((s32 (*)())FN1ST(0x0600FAE8))
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605F5C8 ((s32 (*)())FN(0x0605F5C8))
#define f_0605F7B4 ((s32 (*)())FN(0x0605F7B4))
#define f_0605FCCC ((s32 (*)())FN(0x0605FCCC))
#define f_0605FD3C ((s32 (*)())FN(0x0605FD3C))
#define f_0605FF20 ((s32 (*)())FN(0x0605FF20))
#define f_06060D8C ((s32 (*)())FN(0x06060D8C))
#define f_060621B0 ((s32 (*)())FN(0x060621B0))
#define f_06062B14 ((s32 (*)())FN(0x06062B14))
#define f_06062BEC ((s32 (*)())FN(0x06062BEC))
#define f_06062C2C ((s32 (*)())FN(0x06062C2C))
#define f_06062CBC ((s32 (*)())FN(0x06062CBC))
#define f_06063518 ((s32 (*)())FN(0x06063518))
#define f_06063834 ((s32 (*)())FN(0x06063834))
undefined4 f_0605E06C(void);
void f_0605E170(void);
void f_0605EBBC(void);
void f_0605F1D0(void);
void f_0605F3E8(void);
void f_0605F658(void);
int f_06062D08(void);
void f_060635C8(void);
int f_060637B0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  code *pcVar2;
  
  f_06062CBC();
  s1st_task_add(FN(0x06062D08),0x100);
  f_0605FF20(0x14f0);
  s1st_task_add(FN(0x06060018),0);
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 4) {
    s1st_E5EC(WIDE_WIN_X0,8,WIDE_WIN_X1,0xe7,0x4000,WIDE_CX,0x78);
    s1st_CCD4(0,8,WIDE_X1,0xe7);
    s1st_CB28(5,0xc);
    s1st_CB28(1,0xc);
    f_0605E170();
  }
  else {
    if (sVar1 == 5) {
      f_0605F7B4();
      x002_flag_set(0x290);
      pcVar2 = (code *)FN(0x0605EBBC);
    }
    else if (sVar1 == 10) {
      f_0605F1D0();
      pcVar2 = (code *)FN(0x06063AD8);
    }
    else if (sVar1 == 0xf) {
      pcVar2 = (code *)FN(0x0605F658);
    }
    else {
      if (sVar1 != 0x14) {
        return 0;
      }
      pcVar2 = (code *)FN(0x0605F7B4);
    }
    (*pcVar2)();
  }
  return 0;
}

ORIG(0x0605E170) void f_0605E170(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  word *pwVar6;
  int iVar7;
  
  x002_flag_set(0xc2e);
  x002_cutscene_begin();
  x022_load_char_sprites(0x606481c,0x248000);
  s1st_load_wait();
  x022_cutscene_start(0x606454c);
  x022_camera_move(0x3900000,-1,0x2500000,0);
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar6 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar6 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar6 = 0xaaab;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_actor_get(0x20);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x28);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = 0;
  do {
    iVar4 = x022_actor_get(iVar3 + 0x41);
    *(undefined1 *)(iVar4 + 0x5c) = 0;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x15);
  f_060621B0(0x23,10,0x23,0x15,6,2);
  f_06060D8C(2,0x606492c);
  f_06060D8C(5,0x606493c);
  f_06060D8C(0x15,0x606494c);
  f_06060D8C(0x18,0x6064968);
  f_0605F1D0();
  f_060621B0(0x39,0x3a,0x39,0x3d,6,2);
  s1st_wait_frames(1);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9ba;
  x022_actor_run_script(7,0x60643dc);
  x022_wait(8);
  x022_actor_run_script(0x3e,0x606442c);
  x022_actor_wait_script(7);
  x022_wait(0xf);
  iVar3 = x022_actor_get(0x20);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x28);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x3b00000,0x2400000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3900000,0x2700000);
  x022_actor_set_anim(0x28,2);
  x022_actor_walk_to(0x28,0x3900000,0x2300000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3700000,0x2600000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,0x2000);
  x022_actor_turn_to(0x20,0x2000);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_to(0x1f,0x2000);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(0x28,0x2000);
  x022_actor_set_anim(0x28,1);
  x022_wait(0xf);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x3d,0x20);
  x022_actors_face_each_other(0x28,0x3e);
  x022_wait(0x1e);
  x022_actor_turn_to(7,0x2000);
  x022_actor_turn_to(0x1f,0x2000);
  x022_camera_yaw_to(0xfff80000,0x2d);
  x022_actor_turn_to(0x3d,0x2000);
  x022_actor_turn_to(0x20,0x2000);
  x022_actor_turn_to(0x28,0x2000);
  x022_actor_turn_to(0x3e,0x2000);
  x022_wait(0x2d);
  iVar3 = x022_actor_get(0x3f);
  iVar4 = x022_actor_get(0x40);
  x022_camrig_start();
  s1st_wait_frames(1);
  x022_camrig_bind(iVar3,iVar4,1);
  x022_obj_move_frames(iVar3,0x3ba0000,0xff430000,0x3b40000,0x3c);
  x022_obj_move_frames(iVar4,0x4dc0000,0xfff00000,0x5610000,0x3c);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  iVar7 = 0;
  do {
    iVar5 = x022_actor_get(iVar7 + 0x41);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar7 = iVar7 + 1;
  } while (iVar7 < 6);
  x022_wait(0x3c);
  x022_obj_move_frames(iVar3,0x5880000,0xffcb0000,0x2f00000,0x30);
  x022_obj_move_frames(iVar4,0x2360000,0xffe40000,0x4250000,0x30);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_say(7,0x80);
  x022_obj_move_frames(iVar3,0x2340000,0xff1a0000,0x37a0000,0x3c);
  x022_obj_move_frames(iVar4,0x35c0000,0xffcd0000,0x26f0000,0x3c);
  x022_actor_turn_to(7,-0x2000);
  x022_actor_turn_to(0x1f,-0x2000);
  x022_actor_turn_to(0x3d,-0x2000);
  x022_actor_turn_to(0x20,-0x2000);
  x022_actor_turn_to(0x28,-0x2000);
  x022_actor_turn_to(0x3e,-0x2000);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_actor_set_anim(0x28,4);
  x022_actor_wait_anim(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x1e);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x20,0x3d);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_balloon(7,7);
  x022_actor_balloon(0x1f,7);
  x022_actor_balloon(0x20,7);
  x022_actor_balloon(0x28,7);
  x022_actor_balloon(0x3e,7);
  x022_wait(0x2d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(7,0x3e);
  x022_actors_face_each_other(0x1f,0x28);
  x022_actor_turn_toward(0x20,0x3d);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,0x20);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  iVar7 = 0;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  do {
    iVar5 = x022_actor_get(iVar7 + 0x41);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0x15);
  x022_actors_face_each_other(7,0x3e);
  x022_actors_face_each_other(0x1f,0x28);
  x022_actors_face_each_other(0x20,0x3d);
  f_0605F3E8();
  x022_obj_set_pos3(iVar3,0x2340000,0xfd470000,0x3780000);
  x022_obj_set_pos3(iVar4,0x35b0000,0xfd0e0000,0x2700000);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  (*(volatile u32 *)0x06023B04) = 0x9c0;
  x022_wait(0x3c);
  x022_obj_move_frames(iVar3,0x2340000,0xff1a0000,0x37a0000,0x96);
  x022_obj_move_frames(iVar4,0x35c0000,0xffcd0000,0x26f0000,0x96);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x28,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(7,0x2000);
  x022_actor_turn_to(0x1f,0x2000);
  x022_actor_turn_to(0x3d,0x2000);
  x022_actor_turn_to(0x20,0x2000);
  x022_actor_turn_to(0x28,0x2000);
  x022_actor_turn_to(0x3e,0x2000);
  x022_wait(8);
  x022_obj_move_frames(iVar3,0x35a0000,0xff7d0000,0x34b0000,0x3c);
  x022_obj_move_frames(iVar4,0x4590000,0xffce0000,0x4c10000,0x3c);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_say(0x3d,0x80);
  x022_say(0x28,0x80);
  x022_obj_move_frames(iVar3,0x4b50000,0xffa10000,0x24c0000,0x3c);
  x022_obj_move_frames(iVar4,0x1d00000,0xffce0000,0x43e0000,0x3c);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_say(0x20,0x80);
  x022_say(0x3d,0x80);
  x022_say(7,0x80);
  x022_obj_set_pos3(iVar3,0x2340000,0xff1a0000,0x37a0000);
  x022_obj_set_pos3(iVar4,0x35c0000,0xffcd0000,0x26f0000);
  x022_say(0x3d,0x80);
  x022_obj_move_frames(iVar3,0x2760000,0xff010000,0x4660000,0x1e);
  x022_obj_move_frames(iVar4,0x3950000,0xffcd0000,0x3420000,0x1e);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_wait(0xf);
  x022_obj_move_frames(iVar3,0x2dd0000,0xff4a0000,0x3fe0000,0x28);
  x022_obj_wait_move(iVar3);
  x022_wait(0x18);
  x022_obj_move_frames(iVar3,0x2760000,0xff010000,0x4660000,0x1e);
  x022_obj_move_frames(iVar4,0x42c0000,0xffcd0000,0x3ba0000,0x1e);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_wait(0xf);
  x022_obj_move_frames(iVar3,0x30c0000,0xff470000,0x42b0000,0x28);
  x022_obj_wait_move(iVar3);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_obj_move_frames(iVar3,0x2340000,0xff1a0000,0x37a0000,0x1e);
  x022_obj_move_frames(iVar4,0x35c0000,0xffcd0000,0x26f0000,0x1e);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_actor_turn_toward(0x1f,7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBBC) void f_0605EBBC(void)
{
  word *pwVar1;
  word *pwVar2;
  int iVar3;
  int a1;
  uint uVar4;
  word *pwVar5;
  uint uVar6;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x606491c,0x249000);
  s1st_load_wait();
  x022_cutscene_start(0x606482c);
  x022_camera_move(0x5b00000,-1,0x5500000,0);
  pwVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar5 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x2000;
  *pwVar1 = *pwVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  f_060621B0(0x23,10,0x23,0x15,6,2);
  x022_tint_begin();
  x022_actor_tint(7,0,0,0,0,0);
  iVar3 = x022_actor_get(0x3f);
  a1 = x022_actor_get(0x40);
  x022_camrig_start();
  s1st_wait_frames(1);
  x022_camrig_bind(iVar3,a1,1);
  x022_obj_set_pos3(iVar3,0x4950000,0xff380000,0x3fa0000);
  x022_obj_set_pos3(a1,0x5b00000,0xfff00000,0x5500000);
  s1st_wait_frames(1);
  x022_camrig_stop();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x9ce;
  x022_actor_boing(0x41,1);
  x022_actor_wait_script(0x41);
  x022_say(0x41,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0x1e);
  x022_actor_boing(0x41,2);
  x022_actor_wait_script(0x41);
  x022_say(0x41,0x80);
  x022_actor_vanish_fx(0x41);
  x022_wait(0x3c);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe460000;
  *pwVar1 = 0xf000;
  pwVar1[1] = 0xd6e4;
  x022_camera_set_speed(0x10000,0x8000);
  x022_camera_move(0x5900000,-1,0x5500000,1);
  x022_wait(0x2d);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0x18);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(5);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(7,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x28,7);
  x022_actor_balloon(0x28,5);
  x022_wait(0x2d);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_wait(0xf);
  x022_actor_turn_to(0x28,0);
  x022_actor_balloon(0x28,10);
  x022_say(0x28,0x80);
  x022_actor_turn_toward(7,0x28);
  x022_wait(0xf);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_wait(0xf);
  x022_actor_turn_to(7,-0x6000);
  uVar6 = 0;
  do {
    uVar4 = ((int)(((uVar6 & 0x80000000) != 0) + uVar6) >> 1) + 0x10U & 0x1f;
    uVar4 = uVar4 << 10 | uVar4 << 5 | uVar6 + 0x10 & 0x1f;
    x022_actor_tint(7,1,uVar4,uVar4,uVar4,uVar4);
    x022_wait(1);
    uVar6 = uVar6 + 1;
  } while ((int)uVar6 < 0xf);
  x022_actor_balloon(7,0xb);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3e,0x28);
  x022_actor_turn_toward(0x1f,0x28);
  x022_wait(0x1e);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,7);
  x022_wait(0x12);
  x022_actor_turn_toward(0x20,0x28);
  x022_wait(0x12);
  x022_actor_turn_toward(0x20,7);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x28);
  x022_wait(10);
  x022_actor_turn_toward(0x20,7);
  x022_actor_balloon(0x20,8);
  x022_wait(0x2d);
  x022_actor_turn_toward(0x1f,7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0xf);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x3e,0x1f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x3c);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0xf);
  x022_say(0x3d,0x80);
  x022_actor_boing(7,1);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_tint(7,1,0x4210,0x4210,0x4210,0x4210);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(7,0x3d);
  x022_wait(0xf);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,2);
  iVar3 = x022_actor_get(7);
  if (iVar3 != 0) {
    x022_actor_walk_to(0x3d,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  x022_actor_set_anim(0x20,2);
  iVar3 = x022_actor_get(7);
  if (iVar3 != 0) {
    x022_actor_walk_to(0x20,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  x022_actor_set_anim(0x1f,2);
  iVar3 = x022_actor_get(7);
  if (iVar3 != 0) {
    x022_actor_walk_to(0x1f,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  x022_actor_set_anim(0x28,2);
  iVar3 = x022_actor_get(7);
  if (iVar3 != 0) {
    x022_actor_walk_to(0x28,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
  }
  x022_wait(0x10);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x28,0x10000000,0x10000000);
  x022_wait(0x18);
  x022_actor_run_script(7,0x6064474);
  x022_wait(0x10);
  x022_actor_run_script(0x3e,0x6064474);
  x022_camera_yaw_to(0xc0000,0x5a);
  x022_wait(0x3c);
  x022_tint_end();
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F1D0) void f_0605F1D0(void)
{
  undefined2 uVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  word *pwVar5;
  word *pwVar6;
  int iVar7;
  
  iVar2 = x006_light_get();
  iVar7 = 0;
  *(undefined2 *)(iVar2 + 0x20) = (*(volatile u16 *)0x06064508);
  puVar4 = (undefined2 *)0x60644c8;
  *(undefined2 *)(iVar2 + 0x22) = (*(volatile u16 *)0x0606450A);
  do {
    puVar3 = (undefined2 *)(iVar2 + 0x26);
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    iVar2 = iVar2 + 2;
    iVar7 = iVar7 + 1;
    *puVar3 = uVar1;
  } while (iVar7 < 0x20);
  iVar2 = 0;
  pwVar6 = (word *)0x6067340;
  pwVar5 = (word *)&(*(volatile u16 *)0x060673B8);
  do {
    iVar7 = iVar2 * 2;
    *pwVar6 = 0x2108;
    *(word *)(&(*(volatile u8 *)0x06067348) + iVar7) = 0x1484;
    *(word *)(iVar7 + 0x6067350) = 0x1083;
    *(word *)(iVar7 + 0x6067358) = 0x18a5;
    *(word *)(iVar7 + 0x6067360) = 0xc84;
    *(word *)(iVar7 + 0x6067368) = 0x1d09;
    *(word *)(iVar7 + 0x6067370) = 0x18e7;
    *(word *)(iVar7 + 0x6067378) = 0x1d08;
    *(word *)(iVar7 + 0x6067380) = 0x1d2a;
    *(word *)(iVar7 + 0x6067388) = 0x1d09;
    *(word *)(iVar7 + 0x6067390) = 0x1d09;
    *(word *)(iVar7 + 0x6067398) = 0x35ad;
    *(word *)(iVar7 + 0x60673a0) = 0x39ce;
    *(word *)(iVar7 + 0x60673a8) = 0x39ce;
    *(word *)(iVar7 + 0x60673b0) = 0x216d;
    *pwVar5 = 0x258e;
    *(word *)(iVar7 + 0x60673c0) = 0x258e;
    *(word *)(iVar7 + 0x60673c8) = 0x29d1;
    *(word *)(iVar7 + 0x60673d0) = 0x25d2;
    *(word *)(iVar7 + 0x60673d8) = 0x394a;
    *(word *)(iVar7 + 0x60673e0) = 0x25d5;
    *(word *)(iVar7 + 0x60673e8) = 0x2e14;
    *(word *)(iVar7 + 0x60673f0) = 0x2e14;
    *(word *)(iVar7 + 0x60673f8) = 0x35f4;
    *(word *)(iVar7 + 0x6067400) = 0x329c;
    *(word *)(iVar7 + 0x6067408) = 0x2a59;
    *(word *)(iVar7 + 0x6067410) = 0x2a38;
    *(word *)(iVar7 + 0x6067418) = 0x2a38;
    *(word *)(iVar7 + 0x6067420) = 0x2a59;
    *(word *)(iVar7 + 0x6067428) = 0x2618;
    *(word *)(iVar7 + 0x6067430) = 0x32bf;
    *(word *)(iVar7 + 0x6067438) = 0x32bd;
    pwVar5 = pwVar5 + 1;
    iVar2 = iVar2 + 1;
    pwVar6 = pwVar6 + 1;
  } while (iVar2 < 4);
  (*(volatile u16 *)0x06067480) = (*(volatile u16 *)0x06064508);
  (*(volatile u16 *)0x06067482) = (*(volatile u16 *)0x0606450A);
  (*(volatile u16 *)0x06067478) = (*(volatile u16 *)0x06064508);
  (*(volatile u16 *)0x0606747A) = (*(volatile u16 *)0x0606450A);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_0605FCCC(0x10,2,0xfffffff4);
  f_0605FD3C(0xd,1,0xfffffffa);
  iVar2 = 0;
  pwVar5 = (word *)0x6065dd0;
  do {
    *pwVar5 = 0x25d2;
    iVar2 = iVar2 + 1;
    pwVar5 = pwVar5 + 1;
  } while (iVar2 < 4);
  return;
}

ORIG(0x0605F3E8) void f_0605F3E8(void)
{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  word *pwVar5;
  word *pwVar6;
  
  iVar1 = x006_light_get();
  iVar4 = (*(volatile u32 *)0x06065FF4);
  iVar3 = 0;
  *(undefined2 *)(iVar1 + 0x20) = **(undefined2 **)((*(volatile u32 *)0x06065FF4) + 8);
  *(undefined2 *)(iVar1 + 0x22) = *(undefined2 *)(*(int *)(iVar4 + 8) + 2);
  do {
    iVar4 = iVar3 * 2;
    puVar2 = (undefined2 *)(iVar1 + 0x26);
    iVar1 = iVar1 + 2;
    iVar3 = iVar3 + 1;
    *puVar2 = *(undefined2 *)(iVar4 + *(int *)((*(volatile u32 *)0x06065FF4) + 4));
  } while (iVar3 < 0x20);
  iVar4 = 0;
  pwVar5 = (word *)0x6067340;
  pwVar6 = (word *)&(*(volatile u16 *)0x060673B8);
  do {
    iVar1 = iVar4 * 2;
    *pwVar5 = 0x1800;
    *(word *)(&(*(volatile u8 *)0x06067348) + iVar1) = 0x2040;
    *(word *)(iVar1 + 0x6067350) = 0x2440;
    *(word *)(iVar1 + 0x6067358) = 0x3082;
    *(word *)(iVar1 + 0x6067360) = 0x2840;
    *(word *)(iVar1 + 0x6067368) = 0x3082;
    *(word *)(iVar1 + 0x6067370) = 0x3082;
    *(word *)(iVar1 + 0x6067378) = 0x3082;
    *(word *)(iVar1 + 0x6067380) = 0x3082;
    *(word *)(iVar1 + 0x6067388) = 0x40c4;
    *(word *)(iVar1 + 0x6067390) = 0x40c4;
    *(word *)(iVar1 + 0x6067398) = 0x38c4;
    *(word *)(iVar1 + 0x60673a0) = 0x38c4;
    *(undefined2 *)(iVar1 + 0x60673a8) = 0;
    *(word *)(iVar1 + 0x60673b0) = 0x40c4;
    *pwVar6 = 0x40c4;
    *(word *)(iVar1 + 0x60673c0) = 0x40c4;
    *(word *)(iVar1 + 0x60673c8) = 0x5106;
    *(word *)(iVar1 + 0x60673d0) = 0x40c4;
    *(word *)(iVar1 + 0x60673d8) = 0x4906;
    *(word *)(iVar1 + 0x60673e0) = 0x3042;
    *(word *)(iVar1 + 0x60673e8) = 0x4906;
    *(word *)(iVar1 + 0x60673f0) = 0x4906;
    *(word *)(iVar1 + 0x60673f8) = 0x5148;
    *(word *)(iVar1 + 0x6067400) = 0x5148;
    *(word *)(iVar1 + 0x6067408) = 0x4906;
    *(word *)(iVar1 + 0x6067410) = 0x5148;
    *(word *)(iVar1 + 0x6067418) = 0x5148;
    *(word *)(iVar1 + 0x6067420) = 0x5148;
    *(word *)(iVar1 + 0x6067428) = 0x5148;
    *(word *)(iVar1 + 0x6067430) = 0x5948;
    *(word *)(iVar1 + 0x6067438) = 0x598a;
    pwVar6 = pwVar6 + 1;
    iVar4 = iVar4 + 1;
    pwVar5 = pwVar5 + 1;
  } while (iVar4 < 4);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_0605FCCC(0xfffffff8,0xfffffff8,0xfffffff3);
  f_0605FD3C(0xfffffff4,0xfffffff5,0);
  iVar4 = 0;
  pwVar5 = (word *)0x6065dd0;
  do {
    *pwVar5 = 0x38c4;
    iVar4 = iVar4 + 1;
    pwVar5 = pwVar5 + 1;
  } while (iVar4 < 4);
  return;
}

ORIG(0x0605F658) void f_0605F658(void)
{
  int iVar1;
  uint uVar2;
  word *pwVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  dword dVar7;
  
  iVar5 = 0;
  iVar1 = x006_light_get();
  iVar4 = 0x26;
  do {
    f_0605F5C8(0xc,9,0,iVar1 + iVar4);
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 2;
  } while (iVar5 < 0x18);
  iVar4 = 0;
  dVar7 = 0x6067340;
  iVar5 = 0x6067346;
  iVar1 = 0;
  do {
    f_0605F5C8(0xc,9,0,dVar7);
    f_0605F5C8(0xc,9,0,&(*(volatile u8 *)0x06067342) + iVar1);
    f_0605F5C8(0xc,9,0,iVar1 + 0x6067344);
    f_0605F5C8(0xc,9,0,iVar5);
    iVar5 = iVar5 + 8;
    dVar7 = dVar7 + 8;
    iVar4 = iVar4 + 1;
    iVar1 = iVar1 + 8;
  } while (iVar4 < 0xc);
  uVar6 = 0;
  iVar1 = 0x60;
  do {
    iVar4 = (int)(short)(0xc - (short)((int)(((uVar6 & 0x80000000) != 0) + uVar6) >> 1));
    uVar2 = uVar6;
    if ((int)uVar6 < 0) {
      uVar2 = uVar6 + 3;
    }
    iVar5 = (int)(short)(9 - (short)((int)uVar2 >> 2));
    f_0605F5C8(iVar4,iVar5,0,iVar1 + 0x6067340);
    f_0605F5C8(iVar4,iVar5,0,&(*(volatile u8 *)0x06067342) + iVar1);
    f_0605F5C8(iVar4,iVar5,0,iVar1 + 0x6067344);
    f_0605F5C8(iVar4,iVar5,0,iVar1 + 0x6067346);
    uVar6 = uVar6 + 1;
    iVar1 = iVar1 + 8;
  } while ((int)uVar6 < 0xd);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_0605FCCC(0xfffffffc,0xfffffffc,0xfffffff5);
  iVar1 = 0;
  pwVar3 = (word *)0x6065dd0;
  do {
    *pwVar3 = 0x4210;
    iVar1 = iVar1 + 1;
    pwVar3 = pwVar3 + 1;
  } while (iVar1 < 4);
  return;
}

ORIG(0x06062D08) int f_06062D08(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  word wVar1;
  short sVar2;
  undefined2 uVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  int pipe_r0;
  code *pcVar7;
  uint uVar8;
  short *psVar9;
  int *piVar10;
  dword dVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  
  iVar5 = x002_flag_test(0x13e);
  if (iVar5 == 1) {
    iVar5 = x002_flag_test(0x110);
    if (iVar5 == 0) {
      f_060635C8();
      iVar5 = s1st_task_add(FN(0x060637B0),0);
      return iVar5;
    }
    iVar5 = f_06063834();
    return iVar5;
  }
  iVar5 = x002_flag_test(0x110);
  if (iVar5 == 0) {
    return 0;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
    iVar6 = x002_flag_test(0x280);
    piVar10 = (*(u16 *volatile *)0x06067890);
    iVar5 = (*(volatile u32 *)0x06065FF4);
    if (iVar6 == 1) {
      *(undefined2 *)((*(u16 *volatile *)0x06067890) + 8) = **(undefined2 **)((*(volatile u32 *)0x06065FF4) + 8);
      *(undefined2 *)((int)piVar10 + 0x22) = *(undefined2 *)(*(int *)(iVar5 + 8) + 2);
    }
    else {
      (*(volatile u16 *)0x06067480) = (*(volatile u16 *)0x06067478);
      (*(volatile u16 *)0x06067482) = (*(volatile u16 *)0x0606747A);
    }
  }
  iVar5 = x002_flag_test(0x112);
  if (iVar5 != 0) {
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 0) {
      iVar5 = x002_flag_test(0x2ff);
      uVar14 = 0;
      if (iVar5 == 0) {
        do {
          *(undefined2 *)(uVar14 * 2 + 0x6067ab0) =
               *(undefined2 *)(*(int *)((*(volatile u32 *)0x06065FF4) + 4) + uVar14 * 2);
          uVar14 = (uint)(short)((short)uVar14 + 1);
        } while ((int)uVar14 < 0x20);
        iVar5 = 0;
        do {
          *(undefined2 *)(*(int *)((*(volatile u32 *)0x06065FF4) + 4) + iVar5 * 2) =
               *(undefined2 *)(iVar5 * 8 + 0x6067340);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        iVar5 = 0;
        do {
          *(undefined2 *)((int)(*(u16 *volatile *)0x06067890) + iVar5 * 2 + 0x26) =
               *(undefined2 *)(iVar5 * 2 + *(int *)((*(volatile u32 *)0x06065FF4) + 4));
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        pcVar7 = (code *)0x602a09c;
LAB_060630b6:
        (*pcVar7)(0x2ff);
      }
      else {
        do {
          uVar8 = uVar14;
          if ((int)uVar14 < 0) {
            uVar8 = uVar14 + 3;
          }
          *(undefined2 *)(uVar14 * 2 + 0x6067340) =
               *(undefined2 *)((int)(*(u16 *volatile *)0x06067890) + (short)((uVar8 & 0x3ffff) >> 2) * 2 + 0x26);
          uVar14 = (uint)(short)((short)uVar14 + 1);
        } while ((int)uVar14 < 0x80);
      }
    }
    else {
      iVar5 = x002_flag_test(0x2ff);
      if (iVar5 == 1) {
        uVar14 = 0;
        do {
          uVar8 = uVar14;
          if ((int)uVar14 < 0) {
            uVar8 = uVar14 + 3;
          }
          *(undefined2 *)(uVar14 * 2 + 0x6067340) =
               *(undefined2 *)(*(int *)((*(volatile u32 *)0x06065FF4) + 4) + (short)((uVar8 & 0x3ffff) >> 2) * 2);
          uVar14 = (uint)(short)((short)uVar14 + 1);
        } while ((int)uVar14 < 0x80);
        iVar5 = 0;
        do {
          *(undefined2 *)(*(int *)((*(volatile u32 *)0x06065FF4) + 4) + iVar5 * 2) =
               *(undefined2 *)(iVar5 * 2 + 0x6067ab0);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
        pcVar7 = (code *)0x602a0a8;
        goto LAB_060630b6;
      }
    }
    if ((*(volatile s16 *)0x06065AFA) != -1) {
      *(short *)((int)(*(u16 *volatile *)0x06067890) + (*(volatile u16 *)0x06065AF8) * 2 + 0x26) = (*(volatile u16 *)0x06065AFA);
    }
    if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
      iVar5 = 0;
      if (((*(volatile u16 *)0x060214BA) & 8) == 0) {
        *(undefined2 *)((int)(*(u16 *volatile *)0x06067890) + (*(volatile u16 *)0x06065AF8) * 2 + 0x26) =
             *(undefined2 *)(*(int *)((*(volatile u32 *)0x06065FF4) + 4) + (*(volatile u16 *)0x06065AF8) * 2);
      }
      else {
        do {
          *(undefined2 *)((int)(*(u16 *volatile *)0x06067890) + iVar5 * 2 + 0x26) =
               *(undefined2 *)(iVar5 * 2 + *(int *)((*(volatile u32 *)0x06065FF4) + 4));
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
      }
    }
    uVar15 = 0;
    if (((*(volatile u16 *)0x06065AF4) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
      uVar13 = 0;
      uVar12 = 0;
      if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
          uVar15 = 0xffffffff;
        }
      }
      else {
        uVar15 = 1;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x20) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x100) != 0) {
          uVar13 = 0xffffffff;
        }
      }
      else {
        uVar13 = 1;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
          uVar12 = 0xffffffff;
        }
      }
      else {
        uVar12 = 1;
      }
      if ((*(volatile u16 *)0x060214BA) != 0) {
        (*(volatile u16 *)0x06065AF4) = 3;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x2000) == 0) {
        if ((((*(volatile u16 *)0x060214BA) & 0x1000) != 0) && ((*(volatile u16 *)0x06065AF8) = (*(volatile u16 *)0x06065AF8) + -1, (*(volatile s16 *)0x06065AF8) < 0))
        {
          (*(volatile u16 *)0x06065AF8) = 0;
        }
      }
      else {
        (*(volatile u16 *)0x06065AF8) = (*(volatile u16 *)0x06065AF8) + 1;
        if (0x1f < (*(volatile s16 *)0x06065AF8)) {
          (*(volatile u16 *)0x06065AF8) = 0x1f;
        }
      }
      iVar5 = 0;
      if (((*(volatile u16 *)0x060214BA) & 8) == 0) {
        f_06062C2C(uVar15,uVar13,uVar12,(int)(*(u16 *volatile *)0x06067890) + (*(volatile u16 *)0x06065AF8) * 2 + 0x26);
      }
      else {
        do {
          f_06062C2C(uVar15,uVar13,uVar12,(int)(*(u16 *volatile *)0x06067890) + iVar5 * 2 + 0x26);
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 0x20);
      }
    }
    (*(volatile u16 *)0x06065AFA) = -1;
    if (((*(volatile u16 *)0x060214BA) & 0x4000) != 0) {
      psVar9 = (short *)((int)(*(u16 *volatile *)0x06067890) + (*(volatile u16 *)0x06065AF8) * 2 + 0x26);
      (*(volatile u16 *)0x06065AFA) = *psVar9;
      *psVar9 = 0x1f;
    }
    iVar5 = 0;
    f_06062BEC();
    s1st_debug_print(0x6062cd8,0x1c,0xd);
    do {
      if ((((*(volatile u16 *)0x06065AF8) == 0) && (iVar5 == 0)) || (((*(volatile u16 *)0x06065AF8) == 0x1f && (iVar5 == 2)))) {
        iVar6 = 0;
        do {
          s1st_debug_print(0x6062ce8,iVar6 + 0x1c,iVar5 + 0xe);
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0xd);
      }
      else {
        iVar6 = iVar5 + 0xe;
        uVar3 = *(undefined2 *)((int)(*(u16 *volatile *)0x06067890) + ((*(volatile u16 *)0x06065AF8) + iVar5) * 2 + 0x24);
        s1st_debug_print_dec(0,0x20,iVar6);
        s1st_debug_print_dec(0,0x1d,iVar6);
        s1st_debug_print_dec((uint)uVar3 & 0x1f,0x1a,iVar6);
        s1st_debug_print_dec((int)(*(volatile u16 *)0x06065AF8) + iVar5 + -1,0x16,iVar6);
        if (iVar5 == 1) {
          s1st_debug_print(0x6062cec,0x1a,0xf);
        }
      }
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < 3);
    goto LAB_06063388;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x1000) == 0) {
    if (((*(volatile u16 *)0x060214BA) & 0x2000) != 0) {
      iVar5 = x002_flag_test(0x280);
      if (iVar5 != 1) {
        wVar1 = 0xfd28;
        goto LAB_06062e36;
      }
      piVar10 = (*(u16 *volatile *)0x06067890) + 8;
      sVar2 = *(short *)piVar10;
      wVar1 = 0xfd28;
      goto LAB_06062df0;
    }
  }
  else {
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 1) {
      piVar10 = (*(u16 *volatile *)0x06067890) + 8;
      wVar1 = 0x2d8;
      sVar2 = *(short *)piVar10;
LAB_06062df0:
      *(word *)piVar10 = sVar2 + wVar1;
    }
    else {
      wVar1 = 0x2d8;
LAB_06062e36:
      (*(volatile u16 *)0x06067480) = (*(volatile u16 *)0x06067480) + wVar1;
    }
  }
  if (((*(volatile u16 *)0x060214BA) & 0x4000) == 0) {
    if (((int)(short)(*(volatile u16 *)0x060214BA) & 0x8000U) != 0) {
      iVar5 = x002_flag_test(0x280);
      if (iVar5 != 1) {
        wVar1 = 0xfd28;
        goto LAB_06062e90;
      }
      psVar9 = (short *)((int)(*(u16 *volatile *)0x06067890) + 0x22);
      sVar2 = *psVar9;
      wVar1 = 0xfd28;
      goto LAB_06062e84;
    }
  }
  else {
    iVar5 = x002_flag_test(0x280);
    if (iVar5 == 1) {
      psVar9 = (short *)((int)(*(u16 *volatile *)0x06067890) + 0x22);
      wVar1 = 0x2d8;
      sVar2 = *psVar9;
LAB_06062e84:
      *psVar9 = sVar2 + wVar1;
    }
    else {
      wVar1 = 0x2d8;
LAB_06062e90:
      (*(volatile u16 *)0x06067482) = (*(volatile u16 *)0x06067482) + wVar1;
    }
  }
  bVar4 = false;
  if (((*(volatile u16 *)0x06065AF4) != 0) && ((*(volatile u16 *)0x06065AF6) != 0xc)) goto LAB_06063388;
  if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
    if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
      iVar5 = *(*(u16 *volatile *)0x06067890);
      dVar11 = 0xfff80000;
      goto LAB_06062ed0;
    }
  }
  else {
    dVar11 = 0x80000;
    iVar5 = *(*(u16 *volatile *)0x06067890);
LAB_06062ed0:
    *(*(u16 *volatile *)0x06067890) = iVar5 + dVar11;
    bVar4 = true;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
    bVar4 = !bVar4;
    if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
      iVar5 = (*(u16 *volatile *)0x06067890)[2];
      dVar11 = 0xfff80000;
      goto LAB_06062efe;
    }
  }
  else {
    dVar11 = 0x80000;
    iVar5 = (*(u16 *volatile *)0x06067890)[2];
LAB_06062efe:
    (*(u16 *volatile *)0x06067890)[2] = iVar5 + dVar11;
    bVar4 = false;
  }
  if (bVar4) {
    (*(volatile u16 *)0x06065AF6) = 0;
    (*(volatile u16 *)0x06065AF4) = 0;
  }
  else {
    (*(volatile u16 *)0x06065AF6) = (*(volatile u16 *)0x06065AF6) + 4;
    if (0xc < (*(volatile s16 *)0x06065AF6)) {
      (*(volatile u16 *)0x06065AF6) = 0xc;
    }
    (*(volatile u16 *)0x06065AF4) = 4;
  }
LAB_06063388:
  if (0 < (*(volatile s16 *)0x06065AF4)) {
    (*(volatile u16 *)0x06065AF4) = (*(volatile u16 *)0x06065AF4) + -1;
  }
  (*(volatile u32 *)0x06065BA8) = 0x3c0000;
  (*(volatile u32 *)0x06065BAC) = 0x100000;
  (*(volatile u32 *)0x06065BB0) = 0xf00000;
  s1st_CC60((int)((*(u16 *volatile *)0x06067890) + 0x1a));
  s1st_FAE8();
  s1st_slCalcPoint((*(volatile u32 *)0x06065BA8),(*(volatile u32 *)0x06065BAC),(*(volatile u32 *)0x06065BB0),(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  s1st_CC60((int)((*(u16 *volatile *)0x06067890) + 0x1a));
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  iVar5 = x002_flag_test(0x280);
  if (iVar5 == 1) {
    f_06062B14(0x6065ae0,((undefined1 *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),(*(u16 *volatile *)0x06067890) + 8);
    s1st_debug_print_hex((int)*(short *)((*(u16 *volatile *)0x06067890) + 8),0x20,0x16);
    s1st_debug_print_hex((int)*(short *)((int)(*(u16 *volatile *)0x06067890) + 0x22),0x20,0x17);
  }
  else {
    f_06062B14(0x6065ae0,((undefined1 *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),0x6067480);
    s1st_debug_print_hex((int)(*(volatile u16 *)0x06067480),0x20,0x16);
    s1st_debug_print_hex((int)(*(volatile u16 *)0x06067482),0x20,0x17);
  }
  x006_light_set_vector(*(*(u16 *volatile *)0x06067890),(*(u16 *volatile *)0x06067890)[1],(*(u16 *volatile *)0x06067890)[2]);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFC76),0x20,2);
  s1st_debug_print(0x6062cf0,0x1e,2);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFC74),0x20,3);
  s1st_debug_print(0x6062cf8,0x1e,3);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFCA4),0x20,4);
  s1st_debug_print(0x6062d00,0x1e,4);
  iVar5 = s1st_text_cell_addr(0x1d,0x19);
  s1st_SGL(*(*(u16 *volatile *)0x06067890),iVar5);
  iVar5 = s1st_text_cell_addr(0x1d,0x1a);
  pipe_r0 = ((s32 (*)())s1st_SGL)((*(u16 *volatile *)0x06067890)[2],iVar5);
  return pipe_r0;
}

ORIG(0x060635C8) void f_060635C8(void)
{
  int iVar1;
  int iVar2;
  
  if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
    (*(volatile u8 *)0x06065AFC) = '\0';
    (*(volatile u8 *)0x06065AFD) = '\0';
    (*(volatile u8 *)0x06065AFE) = '\0';
  }
  if (((*(volatile u32 *)0x06065B00) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
    if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
        (*(volatile u8 *)0x06065AFC) = (*(volatile u8 *)0x06065AFC) + -1;
      }
    }
    else {
      (*(volatile u8 *)0x06065AFC) = (*(volatile u8 *)0x06065AFC) + '\x01';
    }
    (*(volatile u32 *)0x06065B00) = 4;
  }
  if (((*(volatile u32 *)0x06065B04) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
    if (((*(volatile u16 *)0x060214BA) & 0x20) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x100) != 0) {
        (*(volatile u8 *)0x06065AFD) = (*(volatile u8 *)0x06065AFD) + -1;
      }
    }
    else {
      (*(volatile u8 *)0x06065AFD) = (*(volatile u8 *)0x06065AFD) + '\x01';
    }
    (*(volatile u32 *)0x06065B04) = 4;
  }
  if (((*(volatile u32 *)0x06065B08) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
    if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
        (*(volatile u8 *)0x06065AFE) = (*(volatile u8 *)0x06065AFE) + -1;
      }
    }
    else {
      (*(volatile u8 *)0x06065AFE) = (*(volatile u8 *)0x06065AFE) + '\x01';
    }
    (*(volatile u32 *)0x06065B08) = 4;
  }
  if (0 < (*(volatile s32 *)0x06065B00)) {
    (*(volatile u32 *)0x06065B00) = (*(volatile u32 *)0x06065B00) + -1;
  }
  if (0 < (*(volatile s32 *)0x06065B04)) {
    (*(volatile u32 *)0x06065B04) = (*(volatile u32 *)0x06065B04) + -1;
  }
  if (0 < (*(volatile s32 *)0x06065B08)) {
    (*(volatile u32 *)0x06065B08) = (*(volatile u32 *)0x06065B08) + -1;
  }
  s1st_debug_print(0x60635b0,0x18,0x14);
  s1st_debug_print_dec((int)(*(volatile u8 *)0x06065AFC),0x18,0x15);
  s1st_debug_print(0x60635b8,0x18,0x16);
  s1st_debug_print_dec((int)(*(volatile u8 *)0x06065AFD),0x18,0x17);
  s1st_debug_print(0x60635c0,0x18,0x18);
  s1st_debug_print_dec((int)(*(volatile u8 *)0x06065AFE),0x18,0x19);
  iVar1 = x002_flag_test(0x281);
  if (iVar1 == 0) {
    iVar1 = *(int *)((*(volatile u32 *)0x06065FF4) + 0x3c);
  }
  else {
    iVar1 = *(int *)((*(volatile u32 *)0x06065FF4) + 0x40);
  }
  iVar2 = 0;
  s1st_dma_copy(0x60678a0,iVar1,0x200);
  do {
    f_06063518((int)(*(volatile u8 *)0x06065AFC),(int)(*(volatile u8 *)0x06065AFD),(int)(*(volatile u8 *)0x06065AFE),iVar2 * 2 + 0x60678a0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x100);
  return;
}

ORIG(0x060637B0) int f_060637B0(void)
{
  int iVar1;
  dword a0;
  
  iVar1 = 1;
  if ((*(volatile u8 *)0x060FFC13) != '\x01') {
    iVar1 = x002_flag_test(0x281);
    if (iVar1 == 0) {
      a0 = 0x25f00800;
    }
    else {
      a0 = 0x25f00a00;
    }
    s1st_dma_copy(a0,0x60678a0,0x200);
    iVar1 = s1st_task_remove(FN(0x060637B0));
  }
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F7B4
void f_0605F7B4(void);

ORIG(0x0605F7B4) void f_0605F7B4(void)
{
  int iVar1;
  word *pwVar2;
  int iVar3;
  int iVar4;
  dword dVar5;
  
  iVar1 = x006_light_get();
  iVar3 = 0;
  iVar4 = 0x26;
  do {
    f_0605F5C8(9,5,0xfffffff9,iVar1 + iVar4);
    iVar4 = iVar4 + 2;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x20);
  *(word *)(iVar1 + 0x4e) = 0x3569;
  *(word *)(iVar1 + 0x50) = 0x2d8d;
  *(word *)(iVar1 + 0x52) = 0x256b;
  *(word *)(iVar1 + 0x54) = 0x29af;
  iVar1 = 0;
  dVar5 = 0x6067340;
  iVar4 = 0x6067346;
  iVar3 = 0;
  do {
    f_0605F5C8(9,6,0xfffffff8,dVar5);
    f_0605F5C8(9,6,0xfffffff8,&(*(volatile u8 *)0x06067342) + iVar3);
    f_0605F5C8(9,6,0xfffffff8,iVar3 + 0x6067344);
    f_0605F5C8(9,6,0xfffffff8,iVar4);
    iVar4 = iVar4 + 8;
    dVar5 = dVar5 + 8;
    iVar1 = iVar1 + 1;
    iVar3 = iVar3 + 8;
  } while (iVar1 < 0x20);
  (*(volatile u16 *)0x06067348) = 0x1109;
  (*(volatile u16 *)0x0606734A) = 0x1109;
  (*(volatile u16 *)0x0606734C) = 0x1109;
  (*(volatile u16 *)0x0606734E) = 0x1109;
  (*(volatile u16 *)0x060673C8) = 0x2df0;
  (*(volatile u16 *)0x060673CA) = 0x2df0;
  (*(volatile u16 *)0x060673CC) = 0x2df0;
  (*(volatile u16 *)0x060673CE) = 0x2df0;
  (*(volatile u16 *)0x06067430) = 0x25f0;
  (*(volatile u16 *)0x06067432) = 0x25f0;
  (*(volatile u16 *)0x06067434) = 0x25f0;
  (*(volatile u16 *)0x06067436) = 0x25f0;
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_0605FCCC(0xfffffffe,0xfffffffb,0xfffffff6);
  iVar1 = 0;
  pwVar2 = (word *)0x6065dd0;
  do {
    *pwVar2 = 0x4210;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 4);
  return;
}

