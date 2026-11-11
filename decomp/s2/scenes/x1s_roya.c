/* X1S_ROYA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_memcpy ((s32 (*)())0x06020F08)
#define f_0605FD90 ((s32 (*)())FN(0x0605FD90))
#define f_0605FE08 ((s32 (*)())FN(0x0605FE08))
#define f_06061134 ((s32 (*)())FN(0x06061134))
void f_0605E06C(void);
undefined4 f_0605E148(void);
void f_0605E3C8(void);
undefined4 f_0605E4E8(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x925);
  if (iVar1 == 1) {
    x002_prefetch_exit(3);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_0605FD90(0xd1,0x6061f5c);
    f_0605FE08(0xd1);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x1b00000,0x6900000);
    x022_wait(10);
    s1st_sound_cmd(0x20c);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E148) undefined4 f_0605E148(void)
{
  code *pcVar1;
  int iVar2;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    pcVar1 = (code *)FN(0x0605EBEC);
  }
  else {
    iVar2 = x002_flag_test(0x3bd);
    if (iVar2 != 0) {
      return 0;
    }
    pcVar1 = (code *)FN(0x0605E3C8);
  }
  (*pcVar1)();
  return 0;
}

ORIG(0x0605E3C8) void f_0605E3C8(void)
{
  u32 pipe_frame[137];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short *psVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  
  f_06061134(((short *)((u8 *)pipe_frame + 0x0)),0x605e1c8,0x6e);
  s1st_memcpy((int)((undefined1 *)((u8 *)pipe_frame + 0x1C8)),0x605e390,0x36);
  iVar6 = 0;
  x002_cutscene_begin();
  iVar3 = 0;
  iVar5 = 0xa8;
  psVar4 = ((short *)((u8 *)pipe_frame + 0x1DC));
  do {
    psVar2 = (short *)(iVar3 * 2 + 0x6061180);
    if (*psVar2 == -1) break;
    iVar1 = x002_force_nibble_get((int)*psVar2 << 2);
    if (iVar1 == 3) {
      iVar6 = iVar6 + 1;
      *psVar4 = *psVar2;
      psVar4 = psVar4 + 2;
      *(short *)((int)((short *)((u8 *)pipe_frame + 0x0)) + iVar5) = *psVar2;
      iVar5 = iVar5 + 0x18;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 7);
  ((short *)((u8 *)pipe_frame + 0x1DC))[iVar6 * 2] = -1;
  ((short *)((u8 *)pipe_frame + 0x0))[(iVar6 + 7) * 0xc] = -1;
  x022_load_char_sprites((int)((undefined1 *)((u8 *)pipe_frame + 0x1C8)),0x238000);
  s1st_load_wait();
  x022_cutscene_start((int)((short *)((u8 *)pipe_frame + 0x0)));
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4E8) undefined4 f_0605E4E8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_camera_move(0x26c0000,-1,0x4ec0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7777;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2ac0000,0x46c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  x022_camera_wait();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x16,0x80);
  x022_actor_set_pos(0x16,0x2ac0000,0x46c0000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x28c0000,0x46c0000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  iVar1 = x002_force_nibble_get(0x8c);
  if (iVar1 == 2) {
    x022_actor_set_pos(0x23,0x2ac0000,0x46c0000);
    x022_actor_set_anim(0x23,2);
    x022_actor_walk_to(0x23,0x28c0000,0x44c0000);
    x022_actor_wait_move(0x23);
    x022_actor_set_anim(0x23,1);
    x022_actor_turn_to(0x23,0);
  }
  x022_actors_face_each_other(0x14,0x16);
  x022_wait(0x1e);
  x022_camera_move(0x28c0000,-1,0x60c0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x38e3;
  x022_camera_follow(0x15,1);
  x022_actor_turn_to(0x14,0);
  x022_actor_turn_to(0x16,0);
  x022_camera_wait();
  x022_wait(0x28);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x10);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(0x15,-0x4000);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_say(0x17,0x80);
  x022_camera_reset_speed();
  x022_camera_move(0x2cc0000,-1,0x60c0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb8e3;
  x022_camera_follow(0x17,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x28c0000,0x5ec0000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_camera_wait();
  x022_camera_move(0x26c0000,-1,0x5ec0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4aaa;
  x022_camera_follow(0x1d,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x2cc0000,0x5ac0000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_toward(0x3e,0x1d);
  x022_wait(0x10);
  x022_say(0x3e,0x80);
  x022_camera_wait();
  x022_camera_move(0x2cc0000,-1,0x5ec0000,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3d27;
  *(dword *)(iVar1 + 4) = 0xfeaaaaab;
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0x3e,0x15);
  x022_wait(0x10);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_to(0x3e,-0x6000);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_wait(0x10);
  x022_say(0x16,0x80);
  x022_camera_move(0x26c0000,-1,0x4ec0000,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7777;
  *(dword *)(iVar1 + 4) = 0xfe000000;
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x3e,0x14);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x17,1);
  x022_actor_boing(0x1d,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_camera_wait();
  x022_wait(0x10);
  x022_say(0x1d,0x80);
  x022_say(0x17,0x80);
  x022_say(0x15,0x80);
  x022_camera_move(0x2ac0000,-1,0x52c0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x38e;
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  x022_wait(0x28);
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x2cc0000,0x5cc0000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  s1st_sound_cmd(0x266);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3e,0x14);
  x022_say(0x3e,0x80);
  x022_camera_move(0x26c0000,-1,0x4ec0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7777;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_actor_turn_toward(0x16,0x14);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x3d,0x80);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  x002_flag_set(0x8e5);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E188 ((s32 (*)())FN(0x0605E188))
undefined4 f_0605EBEC(void);

ORIG(0x0605EBEC) undefined4 f_0605EBEC(void)
{
  /* funcdiff: --stub 060701B0=0,060701A4=0,06070210=0,060701F8=0,060701BC=0,0607018C=0,0607045C=0,0607027C=0,06070060=0,06070030=0,060700E4=0,060700D8=0,06070000=0,0602A330=0,0602A33C=0,060120D8=0,06014260=0,06014090=0,0605E188=-1 --nargs 060701B0=2,060701A4=3,06070210=2,060701F8=2,060701BC=1,0607018C=3,0607045C=2,0607027C=4,06070060=1,06070030=2,060700E4=2,060700D8=2,06070000=1,0602A330=0,0602A33C=0,060120D8=0,06014260=2,06014090=0,0605E188=2 */  /* wait-loop cutscene: the actor/camera/say exports, the fades and the in-file item search are answered at once, so the sequence runs to its end and each call and its arguments are compared */
  u32 pipe_frame[65];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  
  f_06061134(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605eafc,0x24);
  (*(undefined2 *)((u8 *)pipe_frame + 0xF0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0xF2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xF4)) = 0x16;
  (*(undefined2 *)((u8 *)pipe_frame + 0xF6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xF8)) = 0x17;
  (*(undefined2 *)((u8 *)pipe_frame + 0xFA)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xFC)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0xFE)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x100)) = 0xffff;
  x002_cutscene_begin();
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0xF0)),0x238000);
  s1st_load_wait();
  s1st_sound_cmd(0x20);
  x022_cutscene_start((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x022_camera_move(0x26c0000,-1,0x5ac0000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x38e;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x981;
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_turn_toward(0x15,0x1d);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  iVar2 = f_0605E188(0x14,0xf2);
  if (iVar2 == -1) {
    (*(volatile u32 *)0x06023B04) = 0x985;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  (*(volatile u32 *)0x06023B04) = 0x987;
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(0x10);
  x022_say_keep(0x16,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    x002_flag_set(0x8e7);
    (*(volatile u32 *)0x06023B04) = 0x988;
    iVar2 = 4;
  }
  else {
    x002_flag_clear(0x8e7);
    (*(volatile u32 *)0x06023B04) = 0x989;
    iVar2 = 3;
  }
  x022_actor_set_anim(0x3d,iVar2);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  (*(volatile u32 *)0x06023B04) = 0x98a;
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_turn_to(0x15,0x2000);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(0x3d,0x2000);
  x022_wait(0x10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x2ac0000,0x5ac0000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2ac0000,0x5ac0000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2ac0000,0x5ac0000);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x2ac0000,0x5ac0000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x2ac0000,0x5ac0000);
  x022_wait(0x18);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x002_cutscene_end();
  return 0;
}

