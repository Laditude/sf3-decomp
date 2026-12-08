/* X1ATBTL2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_unit_obj ((s32 (*)())0x0605450C)
#define x008_unit_obj_slot ((s32 (*)())0x0605453C)
#define f_0605E414 ((s32 (*)())FN(0x0605E414))
undefined4 f_0605E06C(void);
void f_0605E0F4(int param_1);
void f_0605E190(uint param_1);
void f_0605E258(int param_1);
void f_0605E314(int param_1);
void f_0605E370(void);
void f_0605E3C0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 9) {
    x002_flag_clear(0x10f);
    x002_flag_clear(0x113);
    x002_cutscene_begin();
    f_0605E414();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E0F4) void f_0605E0F4(int param_1)
{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  short *psVar4;
  
  if (param_1 != -1) {
    psVar4 = (short *)0x60613ec;
    iVar3 = 0;
    do {
      iVar3 = iVar3 + 1;
      if (*psVar4 == param_1) break;
      psVar4 = psVar4 + 0xe;
    } while (iVar3 < 0x3c);
    iVar3 = x002_promotion_tier(param_1);
    uVar1 = psVar4[iVar3 * 4 + 2];
    uVar2 = psVar4[iVar3 * 4 + 3];
    (*(volatile u32 *)0x06062C40) = (*(volatile u32 *)0x06062C40) + (uint)uVar2 * -0x10;
    s1st_debug_print_hex((*(volatile u32 *)0x06062C40),0x20,2);
    bank_s2_file_load_cb
              ((int)psVar4[1],(*(volatile u32 *)0x06062C40),(uint)uVar1 << 0xb,(uint)uVar2 * 0x10,FN(0x0605E0C8),
               (*(volatile u32 *)0x06062C40));
  }
  return;
}

ORIG(0x0605E190) void f_0605E190(uint param_1)
{
  int a0;
  int a0_00;
  int *piVar1;
  
  a0 = x008_unit_obj(param_1);
  if (a0 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    x022_camera_move(*(int *)(a0 + 0xc),-1,*(int *)(a0 + 0x14),1);
    x022_camera_wait();
    a0_00 = x005_obj_create(param_1 | 0x1000,*(int *)(a0 + 0xc),*(int *)(a0 + 0x10),
                            *(int *)(a0 + 0x14));
    if ((a0_00 != 0) && (a0 != 0)) {
      x005_obj_set_anim(a0_00,1);
      x005_obj_stop(a0_00);
      piVar1 = (int *)x008_unit_obj_slot(param_1);
      *piVar1 = a0_00;
      x005_obj_free(a0);
    }
    x022_actor_hop(param_1,1);
    x022_wait(5);
    x022_actor_turn_toward(param_1,0x14);
    x022_say(param_1,0x80);
  }
  return;
}

ORIG(0x0605E258) void f_0605E258(int param_1)
{
  int iVar1;
  word wVar2;
  
  iVar1 = x008_unit_obj(param_1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    if (*(int *)(iVar1 + 0xc) < (int)0x4c00001) {
      wVar2 = 0xfbbc;
    }
    else {
      wVar2 = 0x444;
    }
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = wVar2;
    x022_camera_move(*(int *)(iVar1 + 0xc),-1,*(int *)(iVar1 + 0x14) - 0xa00000,1);
    x022_actor_set_speed(param_1,0xa0000,0x50000);
    x022_actor_walk_to(param_1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14) - 0xa00000);
    x022_actor_wait_move(param_1);
    x022_actor_hop(param_1,1);
    x022_say(param_1,0x80);
  }
  return;
}

ORIG(0x0605E314) void f_0605E314(int param_1)
{
  int iVar1;
  
  iVar1 = x008_unit_obj(param_1);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    x022_camera_move(*(int *)(iVar1 + 0xc),-1,*(int *)(iVar1 + 0x14),1);
    x022_camera_wait();
    x022_actor_hop(param_1,1);
    x022_say(param_1,0x80);
  }
  return;
}

ORIG(0x0605E370) void f_0605E370(void)
{
  word *pwVar1;
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x022_camera_move)(0x4d00000,0,0x5500000,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x888;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  word *pwVar1;
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())x022_camera_move)(0x5700000,0xff800000,0x5b00000,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf045;
  pwVar1[1] = 0xf778;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#undef f_0605E414
void f_0605E414(void);

ORIG(0x0605E414) void f_0605E414(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  word *pwVar5;
  short *psVar6;
  int *piVar7;
  int *piVar8;
  word *pwVar9;
  int iVar10;
  word *pwVar11;
  undefined2 *puVar12;
  undefined2 *local_2c;
  int iStack_28;
  
  puVar12 = (undefined2 *)0x6062bc0;
  (*(volatile u32 *)0x06062C40) = 0x290000;
  iVar10 = 0;
  puVar4 = puVar12;
  do {
    *puVar4 = 0xffff;
    iVar10 = iVar10 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar10 < 0x40);
  psVar6 = (short *)0x6061814;
  piVar7 = (int *)0x6061a9c;
  iVar10 = 0;
  pwVar11 = &(*(volatile u16 *)0x06061816);
  local_2c = &(*(volatile u8 *)0x06061828);
  iStack_28 = 0x54;
  do {
    if (*psVar6 == -1) break;
    iVar1 = x002_get_unit_record(iVar10 + 0x15);
    iVar2 = x002_force_nibble_get(iStack_28);
    if ((iVar2 == 2) && (*(short *)(iVar1 + 0x82) != 0)) {
      *pwVar11 = 0xffff;
      iVar1 = s1st_rand16();
      *local_2c = (short)iVar1;
      piVar8 = piVar7 + 1;
      *(int *)(psVar6 + 4) = *piVar7 << 0x10;
      piVar7 = piVar7 + 2;
      *(int *)(psVar6 + 8) = *piVar8 << 0x10;
      *puVar12 = (short)(iVar10 + 0x15);
      puVar12 = puVar12 + 1;
    }
    else {
      *pwVar11 = 0x1103;
    }
    iVar10 = iVar10 + 1;
    pwVar11 = pwVar11 + 0xc;
    psVar6 = psVar6 + 0xc;
    iStack_28 = iStack_28 + 4;
    local_2c = local_2c + 0xc;
  } while (iVar10 < 0x13);
  psVar6 = (short *)0x6061af4;
  piVar7 = (int *)0x6061cbc;
  iVar10 = 0;
  pwVar11 = &(*(volatile s16 *)0x06061AF6);
  iVar1 = 8;
  do {
    if (*psVar6 == -1) break;
    x002_get_unit_record(iVar10 + 2);
    iVar2 = x002_force_nibble_get(iVar1);
    if (iVar2 == 9) {
      *pwVar11 = 0xffff;
      piVar8 = piVar7 + 1;
      *(int *)(psVar6 + 4) = *piVar7 << 0x10;
      piVar7 = piVar7 + 2;
      *(int *)(psVar6 + 8) = *piVar8 << 0x10;
      *puVar12 = (short)(iVar10 + 2);
      puVar12 = puVar12 + 1;
    }
    else {
      *pwVar11 = 0x1103;
    }
    iVar1 = iVar1 + 4;
    iVar10 = iVar10 + 1;
    pwVar11 = pwVar11 + 0xc;
    psVar6 = psVar6 + 0xc;
  } while (iVar10 < 0x11);
  *puVar12 = 0x13;
  x022_actors_add(0x6061814);
  iVar10 = x002_get_unit_record(0x14);
  if (CLS_LE31(CLS_REC((u8 *)iVar10))) {
    x022_actor_set_pos(7,0x10000000,0x10000000);
    iVar10 = 7;
  }
  else {
    x022_actor_set_pos(0,0x10000000,0x10000000);
    iVar10 = 0;
  }
  x022_actor_set_anim(iVar10,0);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_set_anim(0x3f,2);
  x022_camera_move(0x4b00000,-1,0x4f00000,0);
  pwVar9 = (*(s16 *volatile *)0x0603CA80);
  pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  pwVar11 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x888;
  *pwVar11 = *pwVar9;
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar11 + 2) = 0xfeaaaaab;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfeaaaaab;
  iVar10 = x022_camera_obj();
  *(undefined1 *)(iVar10 + 0x5d) = 0;
  s1st_set_sys_byte(5,0x13);
  s1st_set_sys_byte(-7,0x17);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x18);
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  pwVar11[8] = 0;
  pwVar11[9] = 0x20;
  *(dword *)(pwVar11 + 2) = 0xfe000000;
  iVar10 = 0;
  do {
    s1st_set_sys_byte(5,(u16)(0x12U - iVar10 & 0xffff));
    s1st_set_sys_byte(-7,(u16)(0x16U - iVar10 & 0xffff));
    x022_wait(8);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 0xc);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x4b00000,-1,0x3f00000,1);
  x022_wait(0x20);
  x022_camera_rotate(0x40000,0xff340000,0x60,0);
  x022_wait(0x40);
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  pwVar11[8] = 0;
  pwVar11[9] = 0x20;
  *(dword *)(pwVar11 + 2) = 0xfe000000;
  x022_wait(0x20);
  (*(volatile u32 *)0x06023B04) = 0xa1f;
  x022_say(0x3d,0x80);
  x022_say(0x14,0x80);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x4300000,-1,0x5700000,0);
  pwVar9 = (*(s16 *volatile *)0x0603CA80);
  pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  pwVar11 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar9 = 0xec00;
  *pwVar5 = 0xf778;
  *pwVar11 = *pwVar9;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(0x10);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x888;
  x022_camera_move(0x5500000,-1,0x5500000,1);
  x022_camera_wait();
  x022_actor_set_anim(0,1);
  x022_actor_set_anim(7,1);
  x022_wait(0x14);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  x022_actor_set_pos(0x14,0x5500000,0x5500000);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_camera_follow(0x14,1);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4d00000,0x5500000);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4b00000,0x5500000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x14,1);
  iVar10 = 0x15;
  do {
    iVar1 = x008_unit_obj(iVar10);
    if (((iVar1 != 0) && ((*(byte *)(iVar1 + 0x5c) & 0xf) == 1)) && (*(int *)(iVar1 + 0x58) != 0)) {
      *(undefined4 *)(*(int *)(iVar1 + 0x58) + 0x24) = 0;
    }
    iVar10 = iVar10 + 1;
  } while (iVar10 < 0x28);
  f_0605E0F4((int)(*(volatile s16 *)0x06062BC0));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BC2));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BC4));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BC6));
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  f_0605E0F4((int)(*(volatile s16 *)0x06062BC8));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BCA));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BCC));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BCE));
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_say(0x14,0x80);
  f_0605E0F4((int)(*(volatile s16 *)0x06062BD0));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BD2));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BD4));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BD6));
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  f_0605E0F4((int)(*(volatile s16 *)0x06062BD8));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BDA));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BDC));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BDE));
  x022_actors_face_each_other(0x14,0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  f_0605E0F4((int)(*(volatile s16 *)0x06062BE0));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BE2));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BE4));
  f_0605E0F4((int)(*(volatile s16 *)0x06062BE6));
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x1e);
  iVar1 = 0;
  iVar10 = 0x54;
  do {
    iVar2 = x002_get_unit_record(iVar1 + 0x15);
    iVar3 = x002_force_nibble_get(iVar10);
    if ((iVar3 == 2) && (*(short *)(iVar2 + 0x82) != 0)) {
      x022_actor_boing(iVar1 + 0x15,1);
      x022_wait(2);
    }
    iVar1 = iVar1 + 1;
    iVar10 = iVar10 + 4;
  } while (iVar1 < 0x13);
  x022_wait(0xf);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x1e);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(0x14,0x4000);
  iVar1 = 0;
  iVar10 = 0x54;
  do {
    iVar2 = x002_get_unit_record(iVar1 + 0x15);
    iVar3 = x002_force_nibble_get(iVar10);
    if ((iVar3 == 2) && (*(short *)(iVar2 + 0x82) != 0)) {
      x022_actor_boing(iVar1 + 0x15,1);
      x022_wait(2);
    }
    iVar1 = iVar1 + 1;
    iVar10 = iVar10 + 4;
  } while (iVar1 < 0x13);
  x022_wait(0xf);
  x022_actor_balloon(0x14,8);
  x022_wait(0x1e);
  iVar10 = 0;
  s1st_load_wait();
  psVar6 = (short *)0x6061af4;
  x022_actors_add(0x6061af4);
  pwVar11 = &(*(volatile s16 *)0x06061AF6);
  do {
    if (*psVar6 == -1) break;
    if (*pwVar11 != 0x1103) {
      iVar1 = x022_actor_get(iVar10 + 2);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
    }
    iVar10 = iVar10 + 1;
    pwVar11 = pwVar11 + 0xc;
    psVar6 = psVar6 + 0xc;
  } while (iVar10 < 0x11);
  iVar10 = x022_actor_get(0x13);
  *(undefined1 *)(iVar10 + 0x5c) = 0;
  iVar10 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar10 + 0x5c) = 0;
  s1st_sound_cmd(0x20);
  f_0605E190(0x15);
  f_0605E190(0x16);
  f_0605E190(0x17);
  f_0605E190(0x18);
  f_0605E190(0x19);
  f_0605E190(0x1a);
  f_0605E190(0x1c);
  f_0605E190(0x26);
  f_0605E190(0x1b);
  f_0605E190(0x1e);
  f_0605E190(0x21);
  f_0605E190(0x22);
  f_0605E190(0x24);
  f_0605E190(0x25);
  f_0605E190(0x23);
  f_0605E190(0x27);
  x022_actors_face_each_other(0x14,0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x14);
  s1st_sound_cmd(0x277);
  s1st_sound_cmd(0);
  x022_wait(0x30);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x14,0x3e);
  iVar10 = 0x54;
  iVar1 = 0;
  do {
    iVar2 = x002_get_unit_record(iVar1 + 0x15);
    iVar3 = x002_force_nibble_get(iVar10);
    if ((iVar3 == 2) && (*(short *)(iVar2 + 0x82) != 0)) {
      x022_actor_boing(iVar1 + 0x15,1);
    }
    iVar10 = iVar10 + 4;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x13);
  x022_wait(0x20);
  iVar1 = 0;
  iVar10 = 0x54;
  do {
    iVar2 = x002_get_unit_record(iVar1 + 0x15);
    iVar3 = x002_force_nibble_get(iVar10);
    if ((iVar3 == 2) && (*(short *)(iVar2 + 0x82) != 0)) {
      x022_actor_turn_toward(iVar1 + 0x15,0x3e);
    }
    iVar1 = iVar1 + 1;
    iVar10 = iVar10 + 4;
  } while (iVar1 < 0x13);
  x022_wait(0x10);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x5700000,0xff800000,0x5b00000,1);
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf045;
  pwVar11[1] = 0xf778;
  x022_camera_wait();
  x022_wait(0x20);
  x022_actor_boing(0x3e,1);
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  s1st_sound_cmd(0x16);
  f_0605E370();
  x022_wait(0x14);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_wait(0x28);
  f_0605E3C0();
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  f_0605E370();
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x10);
  f_0605E3C0();
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  f_0605E370();
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_wait(0x14);
  f_0605E3C0();
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  f_0605E370();
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_wait(0x30);
  x022_say(0x3d,0x80);
  x022_wait(0x10);
  f_0605E3C0();
  iVar10 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar10 + 0x5c) = 1;
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x5900000,0x6700000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x5700000,0x5f00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x14);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_say(0x3e,0x80);
  x022_wait(0x10);
  iVar10 = 0x54;
  f_0605E370();
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x14,0x3e);
  f_0605E3C0();
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0x10);
  f_0605E370();
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x10);
  f_0605E3C0();
  x022_actor_boing(0x3e,1);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  iVar1 = 0;
  do {
    iVar2 = x002_get_unit_record(iVar1 + 0x15);
    iVar3 = x002_force_nibble_get(iVar10);
    if ((iVar3 == 2) && (*(short *)(iVar2 + 0x82) != 0)) {
      x022_actor_balloon(iVar1 + 0x15,8);
      x022_wait(1);
    }
    iVar1 = iVar1 + 1;
    iVar10 = iVar10 + 4;
  } while (iVar1 < 0x13);
  x022_wait(0xf);
  iVar10 = 0;
  s1st_sound_cmd(0xf0);
  x022_camera_move(0x4d00000,0xffe00000,0x6b00000,1);
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  psVar6 = (short *)0x6061af4;
  pwVar9 = &(*(volatile s16 *)0x06061AF6);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *pwVar11 = 0xf045;
  do {
    if (*psVar6 == -1) break;
    if (*pwVar9 != 0x1103) {
      iVar1 = x022_actor_get(iVar10 + 2);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
    }
    iVar10 = iVar10 + 1;
    pwVar9 = pwVar9 + 0xc;
    psVar6 = psVar6 + 0xc;
  } while (iVar10 < 0x11);
  iVar10 = x022_actor_get(0x13);
  *(undefined1 *)(iVar10 + 0x5c) = 1;
  x022_camera_wait();
  s1st_sound_cmd(0x21);
  f_0605E258(0x13);
  f_0605E258(2);
  f_0605E258(3);
  f_0605E258(4);
  f_0605E258(5);
  f_0605E258(6);
  f_0605E258(8);
  f_0605E258(9);
  iVar10 = x008_unit_obj(9);
  if (iVar10 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    f_0605E314(0x1b);
  }
  iVar10 = x008_unit_obj(0x1b);
  if (iVar10 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
  }
  else {
    f_0605E314(9);
  }
  f_0605E258(10);
  f_0605E258(0xb);
  f_0605E258(0xc);
  f_0605E258(0xd);
  f_0605E258(0xe);
  f_0605E258(0xf);
  f_0605E258(0x10);
  f_0605E258(0x11);
  f_0605E258(0x12);
  x022_say(0x3e,0x80);
  x022_camera_move(0x4d00000,0xffe00000,0x5900000,1);
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x16c;
  *pwVar11 = 0xf31d;
  x022_camera_wait();
  x022_say(0x13,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x13);
  x022_actor_turn_toward(0x14,0x13);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x10);
  x022_camera_move(0x5700000,0xff800000,0x5b00000,1);
  pwVar11 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf045;
  pwVar11[1] = 0xf778;
  x022_camera_wait();
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

