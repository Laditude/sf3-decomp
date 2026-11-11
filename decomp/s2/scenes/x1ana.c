/* X1ANA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_170DC ((s32 (*)())FN1ST(0x060170DC))
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_0605EC24 ((s32 (*)())FN(0x0605EC24))
#define f_060604C8 ((s32 (*)())FN(0x060604C8))
#define f_06060540 ((s32 (*)())FN(0x06060540))
void f_0605E06C(void);
void f_0605E0C8(void);
void f_0605E18C(void);
void f_0605E244(void);
void f_0605E2FC(void);
void f_0605E3B4(void);
void f_0605E46C(void);
undefined4 f_0605E4DC(void);
void f_0605E57C(void);
void f_0605ECC4(void);
void f_0605EDA4(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96b;
  x022_say(0x41,0x80);
  x022_wait(5);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0C8) void f_0605E0C8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060604C8(0x180,0x6062dc8);
  f_06060540(0x180);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2900000,0x5700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E18C) void f_0605E18C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060604C8(0x182,0x6062dc8);
  f_06060540(0x182);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2d00000,0x5d00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E244) void f_0605E244(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060604C8(0x18e,0x6062dc8);
  f_06060540(0x18e);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2100000,0x4400000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2FC) void f_0605E2FC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060604C8(0x186,0x6062dc8);
  f_06060540(0x186);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1f00000,0x2b00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3B4) void f_0605E3B4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xf);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060604C8(0x185,0x6062dc8);
  f_06060540(0x185);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1f00000,0x2900000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E46C) void f_0605E46C(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x8b4,0x80);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0xd00000,0x5900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4DC) undefined4 f_0605E4DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x41);
  s1st_debug_print_hex(*(int *)(iVar1 + 0x18),0,10);
  iVar1 = x022_actor_get(0x42);
  s1st_debug_print_hex(*(int *)(iVar1 + 0x18),0,0xb);
  iVar1 = x002_flag_test(0x811);
  if ((iVar1 == 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 3)) {
    f_0605E57C();
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E57C) void f_0605E57C(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_actor_set_pos(0x48,0x4500000,0x6300000);
  x022_actor_set_pos(0x49,0x4700000,0x6500000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_actor_turn_to(0x14,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_set_pos(0x47,0x2d00000,0x6100000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x2b00000,0x6300000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_pos(0x15,0x2d00000,0x6100000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2d00000,0x6500000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x47);
  x022_actor_turn_toward(0x47,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x48);
  x022_actor_turn_toward(0x15,0x48);
  x022_actor_turn_toward(0x47,0x48);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x47,2);
  x022_wait(0x14);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x4500000,0xffc00000,0x6300000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(0x49,0x48);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x48,0x49);
  x022_wait(10);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_boing(0x48,1);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x48,-0x8000);
  x022_actor_turn_to(0x49,-0x8000);
  x022_wait(10);
  x022_actor_boing(0x48,2);
  x022_actor_boing(0x49,2);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x48,0x49);
  x022_actor_turn_toward(0x49,0x48);
  x022_wait(10);
  x022_actor_set_anim(0x48,3);
  x022_actor_set_anim(0x49,3);
  x022_wait(0x14);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_wait(10);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(10);
  x022_actor_turn_to(0x48,-0x8000);
  x022_actor_turn_to(0x49,-0x8000);
  x022_wait(10);
  x022_actor_set_speed(0x48,0x20000,0x10000);
  x022_actor_set_speed(0x49,0x20000,0x10000);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x4500000,0x4500000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x4700000,0x4500000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_wait(0x32);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_turn_to(0x15,0x4000);
  x022_actor_turn_to(0x47,0x4000);
  x022_camera_move(0x2d00000,0xffc00000,0x6100000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(10);
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x47);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_turn_to(0x14,0x4000);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x47,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x47);
  x022_actor_turn_toward(0x47,0x15);
  x022_wait(10);
  x022_actor_turn_to(0x15,0x4000);
  x022_actor_turn_to(0x47,0x4000);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2d00000,0x6100000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x2d00000,0x6100000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x002_flag_set(0x811);
  return;
}

ORIG(0x0605ECC4) void f_0605ECC4(void)
{
  int iVar1;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06062FB0) = (short)iVar1;
  s1st_vdp1_slot_alloc((int)iVar1,0x20,0x20,1,0,0x10);
  (*(volatile u32 *)0x06061EB0) = s1st_tex_addr((int)(*(volatile u16 *)0x06062FB0));
  s1st_dsp_job_new(0x11,0x6061e58,FN(0x0605EAE8),1);
  s1st_dsp_job_chain(0x11,0x6061e58,FN(0x0605EAE8));
  s1st_dsp_job_chain(0x22,0x6061e80,0);
  f_0605EC24();
  (*(volatile u16 *)0x06061DE6) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061DF2) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061DFE) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061E0A) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061E16) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061E22) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061E2E) = (*(volatile u16 *)0x06062FB0);
  (*(volatile u16 *)0x06061E3A) = (*(volatile u16 *)0x06062FB0);
  s1st_task_add(FN(0x0605EDA4),0x100);
  return;
}

ORIG(0x0605EDA4) void f_0605EDA4(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x14);
  (*(volatile u32 *)0x06062E90) = *(int *)(iVar1 + 0xc);
  iVar1 = x022_actor_get(0x14);
  (*(volatile u32 *)0x06062E94) = *(int *)(iVar1 + 0x10);
  iVar1 = x022_actor_get(0x14);
  (*(volatile u32 *)0x06062E98) = *(int *)(iVar1 + 0x14);
  (*(volatile s16 *)0x06062E8C) = 0;
  (*(volatile s16 *)0x06062E88) = 0;
  (*(volatile s16 *)0x06061EC0) = (*(volatile s16 *)0x06061EC0) + 0x16c;
  (*(volatile s16 *)0x06061EC2) = (*(volatile s16 *)0x06061EC2) + 0xb6;
  iVar1 = x002_flag_test(0x804);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06062EA0) = (*(volatile s32 *)0x06062EA8) + (*(volatile s32 *)0x06061EBC);
    if ((int)0x17fff < (*(volatile u32 *)0x06062EA0)) {
      (*(volatile s32 *)0x06061EBC) = -0x51e;
    }
    (*(volatile u32 *)0x06062EA4) = (*(volatile u32 *)0x06062EA0);
    (*(volatile s32 *)0x06062EA8) = (*(volatile u32 *)0x06062EA0);
    if ((*(volatile u32 *)0x06062EA0) < 1) {
      (*(volatile s32 *)0x06061EBC) = 0x51e;
    }
  }
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x06062E90),(*(volatile u32 *)0x06062E94),(*(volatile u32 *)0x06062E98));
  s1st_09A64((int)(*(volatile s16 *)0x06062E88));
  s1st_09ADC((int)(*(volatile s16 *)0x06062E8A));
  s1st_09B54((int)(*(volatile s16 *)0x06062E8C));
  s1st_slScale((*(volatile u32 *)0x06062EA0),(*(volatile u32 *)0x06062EA4),(*(volatile s32 *)0x06062EA8));
  s1st_170DC(0x6061e44);
  s1st_15650();
  return;
}

