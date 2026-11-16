/* X1STAJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x0605FF16) const u8 hqb_who_0605FF14[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define s1st_memcpy ((s32 (*)())0x06020F08)
#define f_0605E7E0 ((s32 (*)())FN(0x0605E7E0))
void f_0605E06C(void);
int f_0605E148(void);
int f_0605E1A4(void);
undefined4 f_0605E20C(void);
void f_0605E294(void);
int f_0605EA58(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x9a4;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    bank_s2_file_load(0x2ea,0x200000);
    bank_s2_file_load(0x176,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    s1st_load_flush();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E148) int f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = f_0605EA58(0x3d,0x992);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FEEC);
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A4) int f_0605E1A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x986;
  x022_actor_turn_toward(0x3f,0x14);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E20C) undefined4 f_0605E20C(void)
{
  code *pcVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    pcVar1 = (code *)FN(0x0605E294);
  }
  else {
    x002_cutscene_begin();
    f_0605E7E0(0x605fd24);
    x022_set_talk(0x605ff14);
    (*(volatile u32 *)0x0605FEEC) = 0x972;
    pcVar1 = (code *)0x602a33c;
  }
  (*pcVar1)();
  return 0;
}

ORIG(0x0605E294) void f_0605E294(void)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  word *pwVar4;
  int iVar5;
  
  s1st_memcpy((int)((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605e270,0x22);
  iVar5 = 0x17;
  x002_cutscene_begin();
  x022_load_char_sprites((int)((undefined1 *)((u8 *)pipe_frame + 0x0)),0x222000);
  x022_cutscene_start(0x606007c);
  do {
    uVar3 = x002_force_nibble_get(iVar5 << 2);
    if ((uVar3 & 7) != 2) {
      x022_actor_set_pos(iVar5,0x10000000,0x10000000);
    }
    iVar5 = (int)(short)((short)iVar5 + 1);
  } while (iVar5 < 0x1d);
  x022_camera_move(0x4c00000,-1,0x3500000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x9112;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x15,0x4000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_set_pos(0x16,0x4c00000,0x3b00000);
  iVar5 = x022_actor_get(0x16);
  *(undefined1 *)(iVar5 + 0x5c) = 0;
  x022_actor_turn_to(0x16,-0x8000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x15,0x3d);
  x022_wait(0x18);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(0x10);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x10);
  x022_actor_turn_to(0x14,0);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0x18);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_speed(0x15,0x20000,0x10000);
  x022_actor_set_speed(0x3d,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4c00000,0x3700000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4a00000,0x3500000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4e00000,0x3500000);
  x022_wait(0x10);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x3d,1);
  iVar5 = x022_actor_get(0x16);
  *(undefined1 *)(iVar5 + 0x5c) = 1;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x4c00000,0x3900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_camera_yaw_to(0xffdc0000,0x3c);
  x022_wait(0x20);
  x022_actors_face_each_other(0x15,0x3d);
  x022_wait(0x18);
  x022_actor_turn_toward(0x15,0x16);
  x022_actor_turn_toward(0x3d,0x16);
  x022_wait(0x10);
  x022_say(0x15,0x80);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x16,1);
  x022_wait(0x20);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(0xc);
  x022_actor_turn_to(0x16,0);
  x022_wait(0x10);
  x022_actor_turn_to(0x16,-0x8000);
  x022_wait(8);
  x022_say(0x16,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(0x18);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x18);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_toward(0x3d,0x17);
  x022_wait(8);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(0x10);
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4c00000,0x3700000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4c00000,0x3700000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(0x10);
  x022_actor_turn_to(0x16,0x4000);
  iVar5 = x022_actor_get(0x16);
  *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x4a00000,0x3900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar5 = x022_actor_get(0x16);
  *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) | 1;
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4be0000,0x3d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA58) int f_0605EA58(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s2_file_load_wait(0x177,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x989);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x989);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s2_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

