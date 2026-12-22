/* X1FED97.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0606028C ((s32 (*)())FN(0x0606028C))
void f_0605E078(int param_1);
undefined4 f_0605E0C4(void);
void f_0605E0E8(void);
void f_0605EB08(int param_1);

ORIG(0x0605E078) void f_0605E078(int param_1)
{
  uint uVar1;
  
  uVar1 = s1st_rand16();
  *(ushort *)(param_1 + 0x66) =
       (short)((int)uVar1 >> 4) +
       ((short)(((int)uVar1 >> 4) / 0x14) + (short)((int)uVar1 >> 0x1f) +
       (ushort)((uVar1 & 0x80000000) != 0)) * -0x14;
  *(undefined4 *)(param_1 + 0x70) = 0;
  return;
}

ORIG(0x0605E0C4) undefined4 f_0605E0C4(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    f_0605E0E8();
  }
  return 0;
}

ORIG(0x0605E0E8) void f_0605E0E8(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int a0;
  int a1;
  int iVar3;
  word *pwVar4;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061f44,0x220000);
  s1st_load_wait();
  x022_cutscene_start(0x6061e6c);
  x022_camera_move(0x4100000,-1,0x4b00000,0);
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar4 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x9556;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  (*(volatile u16 *)0x060631A8) = 3000;
  s1st_DEC0(0x10000);
  x022_actor_set_speed(7,0x60000,0x30000);
  x022_actor_set_speed(0x1f,0x60000,0x30000);
  x022_actor_set_speed(0x20,0x60000,0x30000);
  x022_actor_set_speed(0x28,0x60000,0x30000);
  x022_actor_set_speed(0x2b,0x60000,0x30000);
  x022_actor_set_speed(0x3d,0x60000,0x30000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9da;
  x022_wait(0x78);
  x022_actor_run_script(0x28,0x6062028);
  x022_actor_turn_to(0x28,0);
  x022_wait(0xf);
  x022_actor_balloon(0x28,5);
  x022_wait(0x1e);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x28,7);
  x022_say(0x28,0x80);
  x022_actor_run_script(7,0x6062028);
  x022_actor_turn_toward(7,0x28);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0xf);
  x022_camera_yaw_to(0xffe20000,0x3c);
  x022_wait(0x2d);
  x022_actor_run_script(0x20,0x6062028);
  x022_wait(0xf);
  x022_actor_turn_toward(0x20,7);
  x022_say(0x20,0x80);
  x022_actor_turn_toward(7,0x20);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0xf);
  x022_actor_run_script(0x2b,0x6062028);
  x022_wait(0xf);
  x022_actor_turn_toward(0x2b,7);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(7,0x2b);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0xf);
  x022_camera_yaw_to(0x480000,0x3c);
  x022_wait(0x2d);
  x022_actor_run_script(0x1f,0x6062028);
  x022_actor_run_script(0x3d,0x6062028);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0xf);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x1f,7);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x1f);
  x022_say(0x20,0x80);
  x022_camera_yaw_to(0xa00000,0x3c);
  x022_wait(0x2d);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0xf);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_actor_set_anim(0x28,1);
  x022_wait(0x1e);
  a0 = x022_actor_get(0x3e);
  a1 = x022_actor_get(0x3f);
  x022_camrig_start();
  s1st_wait_frames(1);
  x022_camrig_bind(a0,a1,1);
  s1st_DEC0(1);
  x022_obj_move_frames(a0,0x38b0000,0xfe9e0000,0x6c70000,0x3c);
  x022_obj_move_frames(a1,0x4240000,0xff030000,0x4b10000,0x3c);
  x022_wait(0x2d);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_wait(0x1e);
  x022_actor_turn_to(0x28,0);
  x022_obj_wait_move(a0);
  x022_obj_wait_move(a1);
  x022_say(0x28,0x80);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_wait(0xf);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(0x28,0x2b);
  x022_say(0x28,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x28);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x28);
  x022_actor_turn_toward(0x1f,0x28);
  x022_actor_turn_toward(0x20,0x28);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_wait(0x14);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,4);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(7,1);
  x022_wait(0xf);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x2b,1);
  x022_wait(0xf);
  x022_actor_run_script(0x3d,0x6061ca4);
  x022_actor_run_script(7,0x6061d0c);
  x022_actor_run_script(0x1f,0x6061cd8);
  x022_actor_run_script(0x20,0x6061d40);
  x022_actor_run_script(0x2b,0x6061db0);
  x022_actor_turn_to(0x28,0);
  iVar3 = x022_actor_get(0x28);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_set_anim(0x28,2);
  x022_actor_walk_to(0x28,0x3f00000,0x5100000);
  x022_wait(0xf);
  x022_obj_move_frames(a0,0x38d0000,0xfe130000,0x6bc0000,0x30);
  x022_obj_move_frames(a1,0x4120000,0xff030000,0x50c0000,0x30);
  x022_actor_wait_move(0x28);
  x022_actor_set_anim(0x28,1);
  iVar3 = x022_actor_get(0x28);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x022_actor_wait_script(0x20);
  x022_actor_wait_script(0x2b);
  x022_wait(0xf);
  x022_obj_wait_move(a0);
  x022_obj_wait_move(a1);
  iVar3 = x006_light_get();
  *(short *)(iVar3 + 0x1c) = *(short *)(iVar3 + 0x1c) + 0x80;
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_camrig_hold();
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x4100000,-1,0x4b00000,1);
  x022_camera_yaw_to(0xfff00000,0x3c);
  x022_wait(0x1e);
  (*(volatile u16 *)0x060631A8) = 0xfec8;
  x022_wait(0x1e);
  x022_camera_wait();
  x022_wait(0xf);
  x022_caminfo_track_off();
  s1st_sound_cmd(0x294);
  x022_obj_move_frames(a0,0x4db0000,0xfefc0000,0x3a20000,0xb4);
  x022_obj_move_frames(a1,0x41e0000,0xff030000,0x54d0000,0xb4);
  x022_obj_wait_move(a0);
  x022_obj_wait_move(a1);
  x022_say(0x20,0x80);
  x022_actor_turn_to(0x3d,0);
  x022_say(0x3d,0x80);
  x022_say(0x2b,0x80);
  x022_say(0x3d,0x80);
  x022_say(7,0x80);
  x022_say(0x1f,0x80);
  x022_say(0x28,0x80);
  (*(volatile u16 *)0x060631A8) = 3000;
  x022_obj_set_pos3(a0,0x50d0000,0xfe660000,0x67f0000);
  x022_obj_set_pos3(a1,0x4130000,0xff130000,0x5360000);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_balloon(7,8);
  x022_actor_balloon(0x1f,8);
  x022_actor_balloon(0x28,8);
  x022_actor_balloon(0x2b,8);
  x022_actor_balloon(0x20,8);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x1e);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(0xf);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4300000,0x5700000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4100000,0x5900000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x20,0x3d);
  x022_wait(0xf);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_turn_toward(0x2b,0x20);
  x022_wait(0x1e);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x28,0x2b);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x28,1);
  x022_wait(0xf);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_turn_toward(0x2b,0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x28,1);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_actor_run_script(0x1f,0x6061de4);
  x022_actor_run_script(0x28,0x6061de4);
  x022_actor_run_script(0x2b,0x6061de4);
  x022_actor_run_script(0x20,0x6061de4);
  x022_actor_run_script(0x3d,0x6061de4);
  x022_actor_wait_script(0x20);
  x022_wait(0xf);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4100000,0x6500000);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0xfb);
  s1st_wait_frames(2);
  s1st_sound_cmd(0xfc);
  s1st_wait_frames(2);
  s1st_sound_cmd(0xfd);
  s1st_wait_frames(2);
  s1st_sound_cmd(0xf0);
  s1st_DEC0(0x10000);
  x022_camrig_stop();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x003_msg_window(0xa3a,0xa0,100,0x101);
  x022_wait(0x1e);
  /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S3 "Chapter 4 End" card or jingle;
   * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD: flag 0x119, the heal and the save offer) */
  if (bank_sync_on()) SYNC_OWN_END_CARD(); else f_0606028C(4,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB08) void f_0605EB08(int param_1)
{
  int iVar1;
  short *psVar2;
  
  psVar2 = (short *)(param_1 + 0x68);
  iVar1 = s1st_cos((int)*psVar2);
  *(int *)(param_1 + 0x10) = (*(volatile u16 *)0x060631A8) * 0x10000 + iVar1 * 8;
  *psVar2 = *psVar2 + 0x16c;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605ECF8 ((s32 (*)())FN(0x0605ECF8))
#define f_0605F684 ((s32 (*)())FN(0x0605F684))
#define f_0605F704 ((s32 (*)())FN(0x0605F704))
#define f_0605FA18 ((s32 (*)())FN(0x0605FA18))
#define f_0605FD48 ((s32 (*)())FN(0x0605FD48))
#define f_060606E0 ((s32 (*)())FN(0x060606E0))
void f_0605EB44(void);

ORIG(0x0605EB44) void f_0605EB44(void)
{
  int iVar1;
  
  u8 *p;

  p = (u8 *)*(*(u32 *volatile *)0x00290000);
  (*(u32 *volatile *)0x060631AC) = (u32)p;
  if ((((int)*p & 2U) == 0) || (((int)*p & 0x80U) != 0)) {
    (*(volatile u32 *)0x060631A4) = 0x29210c;
    (*(volatile u16 *)0x060631A0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060631A4) = 0x60a000c;
    (*(volatile u16 *)0x060631A0) = (*(volatile u16 *)0x060A0008);
  }
  f_0605F684();
  f_0605F704(0x6061fd0);
  f_0605FD48((int)(char)*(undefined2 *)(*(int *)(*(u8 *volatile *)0x060631AC + 0xc) + 0xc));
  f_060606E0();
  iVar1 = f_0605FA18(0x1b);
  *(undefined2 *)(iVar1 + 0x68) = 0;
  iVar1 = f_0605FA18(0x1d);
  *(word *)(iVar1 + 0x68) = 0x5555;
  iVar1 = f_0605FA18(0x1f);
  *(word *)(iVar1 + 0x68) = 0xaaaa;
  (*(volatile u16 *)0x060631A8) = 0xfec8;
  s1st_DEC0(1);
  f_0605ECF8(0xfffffff6,0xfffffff8,0xfffffffc);
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060208) void sc_card_stile_draw(void)
{
    s1st_05544(0x06062F4C, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060230) void sc_card_end_draw(void)
{
    s1st_05544(0x06062F6C, MEM32(0x06023A18) + 0xA0000);
}
