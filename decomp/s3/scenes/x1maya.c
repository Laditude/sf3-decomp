/* X1MAYA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0605F0E8 ((s32 (*)())FN(0x0605F0E8))
#define f_0605F81C ((s32 (*)())FN(0x0605F81C))
#define f_06061544 ((s32 (*)())FN(0x06061544))
void f_0605E1F4(void);
undefined4 f_0605E2DC(void);
int f_0605E3F0(void);
void f_0605EB88(void);

ORIG(0x0605E1F4) void f_0605E1F4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_set_anim(7,1);
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x022_say_face(7,0x80,0xb4);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1000000,0x600000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2DC) undefined4 f_0605E2DC(void)
{
  short sVar1;
  int iVar2;
  
  x002_flag_clear(0x12f);
  x002_flag_set(0x201);
  (*(volatile u8 *)0x060B8047) = 0x21;
  (*(volatile u8 *)0x060B8048) = 0x21;
  iVar2 = x002_flag_test(0x3e2);
  if (iVar2 == 0) {
    x006_light_tint(-8,-6,-2);
    f_0605F81C(0xfffffff0,0xfffffff9,0xfffffffe);
  }
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 1) {
    (*(volatile u32 *)0x06062EF4) = 0xfed40000;
    s1st_task_add(FN(0x0605F678),0x100);
    f_0605E3F0();
  }
  else if (sVar1 == 0x12) {
    (*(volatile u32 *)0x06062EF4) = 0x1b80000;
    s1st_task_add(FN(0x0605F678),0x100);
    f_0605EB88();
  }
  else if (sVar1 == 0x13) {
    s1st_DEC0(1);
    s1st_E590(0x52);
    (*(volatile u32 *)0x06062EF4) = 0x1400000;
    s1st_task_add(FN(0x0605F678),0x100);
    f_0605F0E8();
  }
  else {
    s1st_sound_cmd(0x293);
    (*(volatile u32 *)0x06062EF4) = 0xfed40000;
    s1st_task_add(FN(0x0605F678),0x100);
  }
  return 0;
}

ORIG(0x0605E3F0) int f_0605E3F0(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int a1;
  word *pwVar4;
  int iVar5;
  
  iVar3 = x002_flag_test(0xc91);
  if (iVar3 == 0) {
    x002_flag_set(0xc91);
    x002_cutscene_begin();
    /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
     * out too, until its order has chapters after 4): no S3 "Chapter 5" card here (S3 plays in the Synchronology after
     * switch 37) */
    if (!bank_sync_on()) f_06061544(5,0);
    x022_load_char_sprites(0x6063254,0x220000);
    s1st_load_wait();
    x022_cutscene_start(0x606317c);
    x022_camera_move(0x1100000,-1,0xb00000,0);
    puVar2 = (*(u16 *volatile *)0x0603CA80);
    pwVar4 = (*(u16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    puVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar4 = 0x8889;
    *puVar1 = *puVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x1f);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x28);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x2b);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x20);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_sound_cmd(0x293);
    iVar3 = x022_actor_get(0x3e);
    a1 = x022_actor_get(0x3f);
    x022_camrig_start();
    s1st_wait_frames(1);
    x022_camrig_bind(iVar3,a1,1);
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x1100000,0xb00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_camrig_hold();
    x022_camera_yaw_to(0xc0000,0x3c);
    x022_wait(0x3c);
    x022_caminfo_track_off();
    (*(volatile u32 *)0x06062EF4) = 0xff100000;
    x022_wait(0x1e);
    x022_obj_move_frames(a1,0x1270000,0,0x18a0000,0x3c);
    x022_obj_wait_move(a1);
    x022_wait(0xf);
    x022_obj_move_frames(a1,0x2b30000,0,0xd20000,0x5a);
    x022_obj_wait_move(a1);
    x022_wait(0xf);
    x022_obj_move_frames(a1,0x1270000,0,0x18a0000,0x5a);
    x022_obj_wait_move(a1);
    x022_wait(0xf);
    x022_obj_move_frames(iVar3,0xdf0000,0xfde40000,0xfef00000,0x5a);
    x022_obj_move_frames(a1,0x1c60000,0xff380000,0x2020000,0x5a);
    x022_wait(0x1e);
    x022_obj_wait_move(iVar3);
    x022_obj_wait_move(a1);
    iVar5 = 0;
    x022_camrig_hold();
    do {
      puVar1 = (*(u16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA80)[1] = (*(u16 *volatile *)0x0603CA80)[1] - 0x100;
      *(*(u16 *volatile *)0x0603CA20) = *puVar1;
      (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
      x022_wait(1);
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0xb4);
    x022_caminfo_track_off();
    x022_wait(0x1e);
    x022_obj_move_frames(iVar3,0x16d0000,0xff0f0000,0x2690000,0x3c);
    x022_obj_move_frames(a1,0x1100000,0,0xb00000,0x3c);
    x022_obj_wait_move(iVar3);
    x022_obj_wait_move(a1);
    (*(volatile u32 *)0x06062EF4) = 0xfed40000;
    x022_wait(0x2d);
    iVar5 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar5 = x022_actor_get(0x1f);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar5 = x022_actor_get(0x28);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar5 = x022_actor_get(0x2b);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar5 = x022_actor_get(0x20);
    *(undefined1 *)(iVar5 + 0x5c) = 1;
    iVar5 = x022_actor_get(0x3d);
    *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) & 0xfe;
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1300000,0xb00000);
    iVar5 = x022_actor_get(0x1f);
    *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) & 0xfe;
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0xf00000,0xb00000);
    iVar5 = x022_actor_get(0x2b);
    *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) & 0xfe;
    x022_actor_set_anim(0x2b,2);
    x022_actor_walk_to(0x2b,0x1100000,0x900000);
    x022_wait(8);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x1f,1);
    x022_actor_set_anim(0x2b,1);
    iVar5 = x022_actor_get(0x28);
    *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) & 0xfe;
    x022_actor_set_anim(0x28,2);
    x022_actor_walk_to(0x28,0x1300000,0x900000);
    iVar5 = x022_actor_get(0x20);
    *(byte *)(iVar5 + 0x62) = *(byte *)(iVar5 + 0x62) & 0xfe;
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0xf00000,0x900000);
    x022_wait(4);
    x022_actor_set_anim(0x28,1);
    x022_actor_set_anim(0x20,1);
    x022_wait(0xf);
    x022_actor_boing(0x28,1);
    x022_actor_wait_script(0x28);
    x022_say(0x28,0x80);
    x022_actor_set_anim(0x20,4);
    x022_actor_wait_anim(0x20);
    x022_actor_turn_toward(0x20,7);
    x022_say(0x20,0x80);
    x022_actor_balloon(7,7);
    x022_wait(0x1e);
    x022_actor_boing(0x20,1);
    x022_actor_wait_script(0x20);
    x022_say(0x20,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_actor_turn_toward(0x1f,0x20);
    x022_say(0x1f,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x2b,3);
    x022_actor_wait_anim(0x2b);
    x022_say(0x2b,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_set_anim(0x20,3);
    x022_actor_set_anim(0x28,3);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_set_anim(7,1);
    x022_actor_set_anim(0x1f,1);
    x022_actor_set_anim(0x20,1);
    x022_actor_set_anim(0x28,1);
    x022_actor_turn_to(0x1f,0x4000);
    x022_wait(0x18);
    x022_actor_turn_to(0x1f,-0x2000);
    x022_wait(0x18);
    x022_actor_turn_to(0x1f,0x2000);
    x022_wait(0x18);
    x022_obj_move_frames(iVar3,0xf90000,0xfee40000,0x3f50000,0x3c);
    x022_obj_move_frames(a1,0x1a40000,0x30000,0x14e0000,0x3c);
    x022_obj_wait_move(iVar3);
    x022_obj_wait_move(a1);
    x022_say(0x1f,0x80);
    x022_obj_move_frames(iVar3,0x16d0000,0xff0f0000,0x2690000,0x3c);
    x022_obj_move_frames(a1,0x1100000,0,0xb00000,0x3c);
    x022_obj_wait_move(iVar3);
    x022_obj_wait_move(a1);
    x022_actor_turn_toward(0x1f,7);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_say(0x1f,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_wait(0xf);
    x022_actor_turn_toward(0x3d,7);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actors_face_each_other(7,0x1f);
    x022_wait(0x1e);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actor_set_anim(7,1);
    x022_actor_set_anim(0x28,3);
    x022_actor_set_anim(0x20,3);
    x022_actor_set_anim(0x2b,3);
    x022_actor_wait_anim(0x2b);
    x022_actor_set_anim(0x28,1);
    x022_actor_set_anim(0x20,1);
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
    x022_actor_set_anim(0x2b,2);
    iVar3 = x022_actor_get(7);
    if (iVar3 != 0) {
      x022_actor_walk_to(0x2b,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_actor_set_anim(0x20,2);
    iVar3 = x022_actor_get(7);
    if (iVar3 != 0) {
      x022_actor_walk_to(0x20,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_actor_set_anim(0x3d,2);
    iVar3 = x022_actor_get(7);
    if (iVar3 != 0) {
      x022_actor_walk_to(0x3d,*(int *)(iVar3 + 0xc),*(int *)(iVar3 + 0x14));
    }
    x022_wait(8);
    x022_actor_set_pos(0x1f,0x10000000,0x10000000);
    x022_actor_set_pos(0x2b,0x10000000,0x10000000);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_wait(4);
    x022_actor_set_pos(0x28,0x10000000,0x10000000);
    x022_actor_set_pos(0x20,0x10000000,0x10000000);
    x022_camrig_stop();
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    iVar3 = x002_cutscene_end();
  }
  return iVar3;
}

ORIG(0x0605EB88) void f_0605EB88(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  word *pwVar5;
  int iVar6;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6063370,0x241000);
  s1st_load_wait();
  x022_cutscene_start(0x6063268);
  x022_camera_move(0x900000,-1,0x6f00000,0);
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar5 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x1555;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x002_flag_set(0x13c);
  iVar3 = x022_actor_get(7);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x1f);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x20);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x2b);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x28);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x37);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x3d);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x40);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x37);
  *(undefined1 *)(iVar3 + 0x5d) = 7;
  s1st_DEC0(1);
  (*(volatile u32 *)0x06065A84) = 0x4000000;
  iVar3 = x022_actor_get(0x3e);
  iVar4 = x022_actor_get(0x3f);
  x022_camrig_start();
  s1st_wait_frames(1);
  x022_camrig_bind(iVar3,iVar4,1);
  x022_obj_set_pos3(iVar3,0xfb150000,0xfdf30000,0x53c0000);
  x022_obj_set_pos3(iVar4,0x1da0000,0x240000,0x84f0000);
  x002_flag_set(0x159);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9b0;
  iVar6 = 0;
  do {
    (*(volatile u32 *)0x06062EF4) = (*(volatile u32 *)0x06062EF4) - 0x20000;
    x022_wait(1);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 100);
  x022_obj_move_frames(iVar3,0xff490000,0xfedb0000,0x5b60000,0x96);
  x022_obj_move_frames(iVar4,0xa20000,0xffcc0000,0x6da0000,0x96);
  iVar6 = 0;
  do {
    (*(volatile u32 *)0x06062EF4) = (*(volatile u32 *)0x06062EF4) - 0x20000;
    x022_wait(1);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0x78);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_wait(0x1e);
  x022_actor_turn_to(0x40,0x2000);
  x022_say(0x40,0x80);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(0x1e);
  x022_obj_move_frames(iVar3,0xffc40000,0xff050000,0x53d0000,0x4b);
  x022_obj_move_frames(iVar4,0x2010000,0x250000,0x9070000,0x4b);
  x022_actor_turn_to(7,0x2000);
  x022_actor_turn_to(0x1f,0x2000);
  x022_actor_turn_to(0x3d,0x2000);
  x022_actor_turn_to(0x20,0x2000);
  x022_actor_turn_to(0x2b,0x2000);
  x022_actor_turn_to(0x28,0x2000);
  x022_actor_turn_to(0x37,0x2000);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_wait(0xf);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x28,0x40);
  x022_actor_turn_toward(0x2b,0x40);
  x022_say(0x2b,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_set_anim(0x40,3);
  x022_say(0x40,0x80);
  x022_actor_wait_anim_id(0x40,3);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_obj_move_frames(iVar3,0xff250000,0xfef50000,0x5b80000,0x3c);
  x022_obj_move_frames(iVar4,0x2960000,0x440000,0x82b0000,0x3c);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x20,0x40);
  x022_actor_turn_toward(0x37,7);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(iVar4);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x40);
  x022_actor_turn_toward(0x1f,0x40);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(7,1);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  iVar4 = 0;
  do {
    (*(volatile u32 *)0x06062EF4) = 0xfffe0000;
    x022_wait(1);
    (*(volatile u32 *)0x06062EF4) = 0;
    x022_wait(1);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  x022_obj_move_frames(iVar3,0xfe140000,0xfe8e0000,0x4f40000,0x96);
  iVar3 = 0;
  do {
    (*(volatile u32 *)0x06062EF4) = (*(volatile u32 *)0x06062EF4) - 0x40000;
    x022_wait(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x78);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x12;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_unit_obj ((s32 (*)())0x0605450C)
#define f_0605F74C ((s32 (*)())FN(0x0605F74C))
int f_0605E278(void);
int f_0605E2C8(void);

ORIG(0x0605E278) int f_0605E278(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  f_0605F74C();
  (*(volatile u32 *)0x06023B04) = 0x9ad;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2C8) int f_0605E2C8(void)
{
  int iVar1;
  
  iVar1 = x008_unit_obj(7);
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define f_0606110C ((s32 (*)())FN(0x0606110C))
#undef f_0605F0E8
void f_0605F0E8(void);
void f_0605F678(void);

ORIG(0x0605F0E8) void f_0605F0E8(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int a1;
  uint a1_00;
  word *pwVar4;
  int iVar5;
  uint uVar6;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6063558,0x241000);
  s1st_load_wait();
  x022_cutscene_start(0x6063450);
  x022_camera_move(0x900000,-1,0x6f00000,0);
  puVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar4 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x1555;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x002_flag_set(0x13c);
  iVar3 = x022_actor_get(7);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x1f);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x20);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x2b);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x28);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x37);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x3d);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x40);
  *(dword *)(iVar3 + 0x54) = 0x60663b0;
  iVar3 = x022_actor_get(0x37);
  *(undefined1 *)(iVar3 + 0x5d) = 7;
  s1st_DEC0(1);
  (*(volatile u32 *)0x06065A84) = 0x4000000;
  x002_flag_set(0x159);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar3 = x022_actor_get(0x3e);
  a1 = x022_actor_get(0x3f);
  x022_camrig_start();
  s1st_wait_frames(1);
  x022_camrig_bind(iVar3,a1,1);
  (*(volatile u32 *)0x06023B04) = 0x9bb;
  iVar5 = 0;
  do {
    (*(volatile u32 *)0x06062EF4) = (*(volatile u32 *)0x06062EF4) - 0x20000;
    x022_wait(1);
    iVar5 = iVar5 + 1;
  } while (0x9f >= iVar5);
  x022_actor_boing(0x28,(iVar5 > 0x9f));
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(0x40,0x2b);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0xf);
  x022_actor_turn_to(0x40,-0x2000);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_actor_turn_toward(0x40,7);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,0x4000);
  x022_obj_move_frames(iVar3,0xffaf0000,0xfecf0000,0x5680000,0x5a);
  x022_obj_move_frames(a1,0x1b50000,0xffc00000,0x6f30000,0x5a);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(a1);
  x022_obj_move_frames(iVar3,0x1390000,0xfecf0000,0x6d60000,0x3c);
  x022_obj_move_frames(a1,0x4340000,0xffc00000,0x78a0000,0x3c);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(a1);
  x022_obj_move_frames(iVar3,0xa540000,0x7a0000,0x8fa0000,0x96);
  x022_obj_move_frames(a1,0xd4f0000,0x16c0000,0x9ae0000,0x96);
  x022_wait(100);
  uVar6 = 0;
  a1_00 = 0;
  do {
    s1st_set_sys_byte(5,a1_00);
    s1st_wait_frames(1);
    uVar6 = uVar6 + 1;
    a1_00 = uVar6 & 0xffff;
  } while ((int)uVar6 < 0x20);
  x022_obj_wait_move(iVar3);
  x022_obj_wait_move(a1);
  x022_say(0x20,0x80);
  x022_say(0x40,0x80);
  x022_say(0x3d,0x80);
  x022_say(0x1f,0x80);
  x022_say(0x3d,0x80);
  x022_say(0x40,0x80);
  x022_obj_set_pos3(iVar3,0xffaf0000,0xfecf0000,0x5680000);
  x022_obj_set_pos3(a1,0x900000,0xffc00000,0x6f00000);
  s1st_set_sys_byte(5,0);
  x022_wait(1);
  s1st_DEC0(0x10000);
  x022_actor_boing(0x37,1);
  x022_actor_wait_script(0x37);
  x022_actor_turn_toward(0x37,0x40);
  x022_say(0x37,0x80);
  x022_actor_turn_toward(0x40,0x37);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_run_script(0x40,0x60633fc);
  x022_actor_wait_script(0x40);
  x022_actor_turn_to(0x40,0x4000);
  f_0606110C(0xd0,0x6064b98);
  x022_wait(0x20);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4700000,0x2b00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_run_script(0x20,0x6063388);
  x022_wait(0xf);
  x022_actor_run_script(0x1f,0x6063388);
  x022_wait(0xf);
  x022_actor_run_script(0x2b,0x6063388);
  x022_wait(0xf);
  x022_actor_run_script(7,0x6063388);
  x022_wait(0xf);
  x022_actor_run_script(0x28,0x6063388);
  x022_wait(0xf);
  x022_actor_run_script(0x3d,0x6063388);
  x022_wait(0xf);
  x022_actor_run_script(0x37,0x6063388);
  x022_actor_wait_script(0x37);
  f_0606110C(0xd0,0x6064bf8);
  iVar3 = 0;
  x022_wait(0x20);
  do {
    (*(volatile u32 *)0x06062EF4) = (*(volatile u32 *)0x06062EF4) + 0x20000;
    x022_wait(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x78);
  iVar3 = 0;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  do {
    (*(volatile u32 *)0x06062EF4) = (*(volatile u32 *)0x06062EF4) + 0x20000;
    x022_wait(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x1e);
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x13;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F678) void f_0605F678(void)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x0606356E));
  (*(volatile u32 *)0x06065AA0) = (*(volatile u32 *)0x06062EF4) + iVar1 * 0x10;
  (*(volatile u32 *)0x06065AE0) = (*(volatile u32 *)0x06065AA0);
  (*(volatile u32 *)0x06065B60) = (*(volatile u32 *)0x06065AA0);
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06063570));
  (*(volatile u32 *)0x06065AC0) = (*(volatile u32 *)0x06062EF4) + iVar1 * 0x10;
  (*(volatile u32 *)0x06065B00) = (*(volatile u32 *)0x06065AC0);
  (*(volatile u32 *)0x06065B40) = (*(volatile u32 *)0x06065AC0);
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06063572));
  (*(volatile u32 *)0x06065A80) = (*(volatile u32 *)0x06062EF4) + iVar1 * 0x10;
  (*(volatile u32 *)0x06065B20) = (*(volatile u32 *)0x06065A80);
  (*(volatile u32 *)0x06065B80) = (*(volatile u32 *)0x06065A80);
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06065A80) = 0;
  }
  (*(volatile u16 *)0x0606356E) = (*(volatile u16 *)0x0606356E) + 0x16c;
  (*(volatile u16 *)0x06063570) = (*(volatile u16 *)0x06063570) + 0x16c;
  (*(volatile u16 *)0x06063572) = (*(volatile u16 *)0x06063572) + 0x16c;
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x060614C0) void sc_card_stile_draw(void)
{
    s1st_05544(0x06064F08, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x060614E8) void sc_card_end_draw(void)
{
    s1st_05544(0x06064F28, MEM32(0x06023A18) + 0xA0000);
}
