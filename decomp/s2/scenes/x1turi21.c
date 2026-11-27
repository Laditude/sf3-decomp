/* X1TURI21.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
void f_0605E080(void);
void f_06060458(void);
void f_060605C4(int *param_1,uint param_2);
void f_060606F8(int *param_1,int param_2);
void f_06060A2C(undefined4 param_1,uint param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  undefined2 *puVar1;

  /* (BANK_SYNC, 28 Nov 2026: the waterfall) the meeting at the bridge plays from S1's side (scene 97), so the
   * Synchronology drops this scene (transitions_flow_2026-11-22 12); its saved writes still happen, unseen (the user, round
   * 45: "a)", "Its two changes still happen, unseen (Zero leaves Medion's force there)"; "The Zero/Eldar patch is just going
   * to be a way of swapping them so that Eldar takes Zero's role in the story while Zero stays with Synbios."): Zero out of
   * Medion's force, the party size 12, flag 0x10D cleared, then its exit 1 (102.1, part D) at once, the screen black */
  if (bank_sync_on()) {
    x002_force_nibble_set(0x6c,0);
    x002_force_party_resize(0xc);
    x002_flag_clear(0x10d);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    return;
  }
  x002_cutscene_begin();
  s1st_load_wait();
  x022_load_char_sprites(0x60611b0,0x25b800);
  s1st_load_wait();
  x022_cutscene_start(0x60611c4);
  (*(volatile u32 *)0x06023B04) = 0x9b8;
  x022_actor_set_pos(0,0x3c00000,0x2a00000);
  x022_actor_turn_to(0,-0x4000);
  x022_camera_follow(0x3f,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_sound_cmd(0x228);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_yaw_to(0xffd30000,0x5a);
  x022_wait(0x5a);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say_face(1,0x80,1);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x1e);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_turn_toward(0x14,0x1b);
  x022_wait(0x1e);
  x022_actor_boing(0x1b,2);
  x022_wait(0xf);
  x022_actor_walk_to(0x1b,0x3300000,0x2700000);
  x022_actor_wait_move(0x1b);
  x022_actor_boing(0x16,2);
  x022_say(0x16,0x80);
  x022_actor_turn_toward(0x1b,0x16);
  x022_camera_follow(0x16,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_boing(0x17,2);
  x022_say(0x17,0x80);
  x022_say_face(9,0x80,9);
  x022_actor_boing(0x1b,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x1b,9);
  x022_say(0x1b,0x80);
  x022_camera_follow(0x3f,1);
  x022_camera_yaw_to(0x2d0000,0x3c);
  x022_wait(0x3c);
  x022_actor_set_speed(9,0x80000,0x10000);
  x022_actor_set_anim(9,2);
  x022_actor_walk_to(9,0x3c00000,0x2700000);
  x022_actor_wait_move(9);
  x022_actor_set_anim(9,1);
  x022_wait(0x1e);
  x022_say_face(9,0x80,9);
  x022_actor_turn_toward(0,9);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say_face(0,0x80,0);
  x022_camera_yaw_to(0xffd30000,0x1e);
  x022_wait(0x1e);
  x022_actor_boing(0x14,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x14,0);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0x14);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x14,0x3e);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actors_face_each_other(0x14,0x3e);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0xf);
  x022_actors_face_each_other(0,1);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actors_face_each_other(0x14,0x15);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,10);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_camera_follow(10,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_wait();
  x022_actor_turn_toward(10,0x3d);
  x022_actor_boing(10,2);
  x022_wait(0xf);
  x022_actor_turn_toward(10,0x14);
  x022_actor_boing(10,2);
  x022_actor_wait_script(10);
  x022_say_face(10,0x80,10);
  x022_camera_follow(0x3f,1);
  x022_camera_yaw_to(0xffd30000,0x1e);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0);
  x022_wait(10);
  x022_actor_boing(0x14,1);
  x022_say(0x14,0x80);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_actor_turn_toward(0,0x14);
  x022_say_face(0,0x80,0);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_boing(0x15,2);
  x022_wait(0xf);
  x022_actor_turn_to(0x15,-0x4000);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0,0x14);
  x022_actor_turn_toward(1,0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x14,0);
  x022_actor_turn_toward(0x15,0);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x1b,0x10014,0x6061628);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x900000,0x2b00000);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x900000,0x2b00000);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x900000,0x2b00000);
  x022_wait(0x3c);
  x002_force_nibble_set(0x6c,0);
  x002_force_party_resize(0xc);
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_clear(0x10d);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x06060458) void f_06060458(void)
{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  ushort uVar5;
  int iVar4;
  uint uVar6;
  int iVar7;
  uint uVar8;
  
  iVar7 = 0;
  do {
    uVar8 = 0;
    do {
      if (iVar7 == 0) {
        uVar2 = uVar8;
        if ((int)uVar8 < 0) {
          uVar2 = uVar8 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + 3;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar3 = uVar8;
        if ((int)uVar8 < 0) {
          uVar3 = uVar8 + 3;
        }
        uVar6 = ((int)uVar3 >> 2) + (uVar8 & 1) + 1;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar5 = (ushort)((uVar2 & 0x1f) << 10) | (ushort)((uVar6 & 0x1f) << 5);
        uVar1 = (ushort)((int)uVar3 >> 2) & 0x1f;
      }
      else {
        uVar2 = uVar8 - 0x40;
        if ((int)uVar2 < 0) {
          uVar2 = 0;
        }
        iVar4 = uVar2 * 3;
        if (iVar4 < 0) {
          iVar4 = iVar4 + 3;
        }
        uVar3 = iVar4 >> 2;
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        uVar2 = (int)(((uVar2 & 0x80000000) != 0) + uVar2) >> 1 & 0x1f;
        uVar1 = (ushort)uVar2;
        uVar5 = (ushort)((uVar3 & 0x1f) << 10) | (ushort)(uVar2 << 5);
      }
      *(ushort *)(iVar7 * 0x100 + 0x606240cU + uVar8 * 2) = uVar5 | uVar1 | 0x8000;
      uVar8 = uVar8 + 1;
    } while ((int)uVar8 < 0x80);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 2);
  return;
}

ORIG(0x060605C4) void f_060605C4(int *param_1,uint param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int a1;
  
  iVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < iVar5 * iVar6; iVar4 = iVar4 + 1) {
      iVar3 = s1st_rand16();
      *(ushort *)(*param_1 + iVar4 * 4) = ((ushort)iVar3 & 0x3ff) - 2000;
      *(undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < iVar5 * iVar6) {
      do {
        iVar3 = iVar4 * 4;
        *(word *)(iVar3 + param_1[5]) = 0xff;
        *(word *)(param_1[5] + iVar3 + 2) = 0xb4;
        if ((iVar4 < iVar5) || (iVar5 * (iVar6 + -1) <= iVar4)) {
          *(word *)(param_1[5] + iVar3 + 2) = 0xb4;
          *(word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < iVar5 * iVar6);
    }
    *(undefined2 *)param_1[5] = 0;
    *(undefined2 *)(param_1[5] + 2) = 0x10;
    iVar5 = iVar5 * iVar6 * 4;
    *(undefined2 *)(param_1[5] + iVar5 + -4) = 0;
    *(undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
  }
  else {
    iVar4 = 0;
    if ((param_2 & 1) == 0) {
      do {
        iVar4 = iVar4 + 1;
        iVar3 = s1st_rand16();
        a1 = iVar5 * iVar6;
        iVar1 = s1st___sdivsi3(iVar3,a1);
        iVar2 = s1st_rand16();
        *(ushort *)((iVar3 - iVar1 * a1) * 4 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0
        ;
        s1st_rand16();
      } while (iVar4 < 2);
    }
  }
  return;
}

ORIG(0x060606F8) void f_060606F8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int a1;
  int iVar4;
  bool bVar5;
  int iVar6;
  int iStack_28;
  
  a1 = param_1[8];
  iVar4 = param_1[9];
  if (param_2 == 0) {
    iVar2 = 0;
    bVar5 = a1 * iVar4 < 1;
    if (!bVar5) {
      do {
        iVar1 = iVar2 * 4;
        iVar2 = iVar2 + 1;
        *(undefined2 *)(*param_1 + iVar1) = 0;
        *(undefined2 *)(iVar1 + *param_1 + 2) = 0;
      } while (iVar2 < a1 * iVar4);
      bVar5 = a1 * iVar4 < 1;
    }
    if (!bVar5) {
      iVar2 = 0;
      do {
        iVar1 = iVar2 * 4;
        *(word *)(iVar1 + param_1[5]) = 0xff;
        *(word *)(param_1[5] + iVar1 + 2) = 0x80;
        if (iVar2 < a1) {
          *(undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(undefined2 *)(iVar1 + param_1[5]) = 0x28;
        }
        if (a1 * (iVar4 + -1) <= iVar2) {
          *(undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(word *)(iVar1 + param_1[5]) = 0xf0;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < a1 * iVar4);
    }
  }
  else {
    iStack_28 = 0;
    do {
      iVar2 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar2,a1);
      iVar6 = a1 * (iVar4 + -1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(ushort *)(uVar3 * 4 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      *(ushort *)((uVar3 ^ 1) * 4 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar2,a1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(ushort *)(*param_1 + uVar3 * 4) = ((ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      *(ushort *)(*param_1 + (uVar3 ^ 1) * 4) = ((ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = param_2 * 2;
      iVar1 = s1st___sdivsi3(iVar2,a1);
      uVar3 = iVar6 + (iVar2 - iVar1 * a1);
      iVar2 = s1st_rand16();
      *(ushort *)(*param_1 + uVar3 * 4) = ((ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      *(ushort *)(*param_1 + (uVar3 ^ 1) * 4) = ((ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iStack_28 = iStack_28 + 1;
    } while (iStack_28 < 1);
  }
  return;
}

ORIG(0x06060A2C) void f_06060A2C(undefined4 param_1,uint param_2)
{
  uint uVar1;
  
  uVar1 = param_2;
  if ((int)param_2 < 0) {
    uVar1 = param_2 + 3;
  }
  uVar1 = uVar1 >> 2 & 0x1f;
  (*(volatile u32 *)0x0606460C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x06064610) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064610) = (*(volatile u32 *)0x06064610) + uVar1 * 0x40;
  (*(volatile u32 *)0x06064614) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064614) = (*(volatile u32 *)0x06064614) + uVar1 * 0x40;
  (*(volatile u32 *)0x06064618) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)0x0606461C) = 0;
  (*(volatile u32 *)0x06064624) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x06064624) = (0x1f - uVar1) * 0x40 + (*(volatile u32 *)0x06064624);
  (*(volatile u32 *)0x06064628) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x0606462C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064630) = uVar1 * 0x20;
  (*(volatile u32 *)0x06064634) = 0;
  uVar1 = param_2 * 2 & 0x1f;
  (*(volatile u32 *)0x0606463C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
  (*(volatile u32 *)0x06064640) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064640) = (*(volatile u32 *)0x06064640) + uVar1 * 0x40;
  (*(volatile u32 *)0x06064644) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x06064644) = (*(volatile u32 *)0x06064644) + uVar1 * 0x40;
  (*(volatile u32 *)0x06064648) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)0x0606464C) = 2;
  (*(volatile u32 *)0x06064654) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
  (*(volatile u32 *)0x06064654) = (0x1f - uVar1) * 0x40 + (*(volatile u32 *)0x06064654);
  (*(volatile u32 *)0x06064658) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x0606465C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x06064660) = uVar1 * 0x20;
  (*(volatile u32 *)0x06064664) = 2;
  uVar1 = param_2 * 3 & 0x1f;
  (*(volatile u32 *)0x06064670) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x0606466C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x0606466C) = (*(volatile u32 *)0x0606466C) + uVar1 * 0x40;
  (*(volatile u32 *)0x06064674) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
  (*(volatile u32 *)0x06064674) = (*(volatile u32 *)0x06064674) + uVar1 * 0x40;
  (*(volatile u32 *)0x06064678) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)0x0606467C) = 3;
  (*(volatile u32 *)0x06064688) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x06064688) = (*(volatile u32 *)0x06064688) + (0x1f - uVar1) * 0x40;
  (*(volatile u32 *)0x06064684) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x0606468C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
  (*(volatile u32 *)0x06064690) = uVar1 * 0x20;
  (*(volatile u32 *)0x06064694) = 3;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
void f_06060C44(void);

ORIG(0x06060C44) void f_06060C44(void)
{
  int iVar1;
  dword a1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  a1 = 0x60621a8;
  iVar2 = 0;
  do {
    s1st_dsp_job_new(0x11,iVar2 + 0x6062130,FN(0x060605C4),1);
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar3 * 2 + 0x6062360)));
    *(int *)(a1 + 0x30) = iVar1;
    s1st_dsp_job_new(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x28;
  } while (iVar3 < 2);
  (*(volatile u32 *)0x0606460C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x06064610) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064614) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x0606461C) = 0;
  (*(volatile u32 *)0x06064620) = 0;
  (*(volatile u32 *)0x06064618) = 0x400;
  (*(volatile u32 *)0x06064624) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x06064624) = (*(volatile u32 *)0x06064624) + 0x7c0;
  (*(volatile u32 *)0x06064628) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x0606462C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064630) = 0;
  (*(volatile u32 *)0x06064634) = 0;
  (*(volatile u32 *)0x06064638) = 0;
  (*(volatile u32 *)0x0606463C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
  (*(volatile u32 *)0x06064640) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064644) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x06064648) = 0x400;
  (*(volatile u32 *)0x0606464C) = 3;
  (*(volatile u32 *)0x06064650) = 0;
  (*(volatile u32 *)0x06064654) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
  (*(volatile u32 *)0x06064654) = (*(volatile u32 *)0x06064654) + 0x7c0;
  (*(volatile u32 *)0x06064658) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x0606465C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x06064660) = 0;
  (*(volatile u32 *)0x06064664) = 3;
  (*(volatile u32 *)0x06064668) = 0;
  (*(volatile u32 *)0x06064670) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x0606466C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x06064674) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x06064678) = 0x400;
  (*(volatile u32 *)0x0606467C) = 3;
  (*(volatile u32 *)0x06064680) = 0;
  (*(volatile u32 *)0x06064688) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062360)));
  (*(volatile u32 *)0x06064688) = (*(volatile u32 *)0x06064688) + 0x7c0;
  (*(volatile u32 *)0x06064684) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  (*(volatile u32 *)0x0606468C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062366)));
  iVar2 = 0;
  (*(volatile u32 *)0x06064690) = 0;
  (*(volatile u32 *)0x06064694) = 3;
  (*(volatile u32 *)0x06064698) = 0;
  iVar3 = 0x90;
  do {
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar2 * 2 + 0x606236a)));
    *(int *)(((u8 *)0x06064610) + iVar3) = iVar1;
    iVar1 = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062362)));
    *(int *)(iVar3 + 0x606460c) = iVar1;
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar2 * 2 + 0x6062376)));
    *(int *)(((u8 *)0x06064614) + iVar3) = iVar1;
    if (iVar2 == 5) {
      *(undefined4 *)(((u8 *)0x06064618) + iVar3) = 0x100;
    }
    else {
      *(undefined4 *)(((u8 *)0x06064618) + iVar3) = 0x400;
    }
    *(undefined4 *)(((u8 *)0x0606461C) + iVar3) = 2;
    *(undefined4 *)(((u8 *)0x06064620) + iVar3) = 0;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x18;
  } while (5 >= iVar2);
  s1st_dsp_job_new(0x33,0x606460c,FN(0x06060A2C),((s32)(5 < iVar2)));
  iVar3 = 1;
  iVar2 = 0x18;
  do {
    s1st_dsp_job_chain(0x33,iVar2 + 0x606460c,0);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x18;
  } while (iVar3 < 4);
  (*(volatile u32 *)0x06064730) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606236E)));
  (*(volatile u32 *)0x0606472C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062364)));
  (*(volatile u32 *)0x06064734) = s1st_tex_addr(0x21);
  (*(volatile u32 *)0x06064738) = 0x400;
  (*(volatile u32 *)0x0606473C) = 1;
  (*(volatile u32 *)0x06064740) = 1;
  s1st_dsp_job_chain(0x33,0x606472c,0);
  iVar3 = 4;
  iVar2 = 0x60;
  do {
    s1st_dsp_job_chain(0x33,iVar2 + 0x606460c,0);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x18;
  } while (iVar3 < 0xc);
  f_06060458();
  s1st_dsp_job_new(0x11,0x606225c,FN(0x060606F8),1);
  (*(volatile u32 *)0x060622B4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  s1st_dsp_job_chain(0x22,0x6062284,0);
  (*(volatile u32 *)0x06064D48) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  (*(volatile u32 *)0x06064D44) = s1st_tex_addr(0x1e);
  (*(volatile u32 *)0x06064D4C) = s1st_tex_addr(0);
  (*(volatile u32 *)0x06064D4C) = (*(volatile u32 *)0x06064D4C) + 0x1400;
  (*(volatile u32 *)0x06064D50) = 0x200;
  (*(volatile u32 *)0x06064D54) = 3;
  (*(volatile u32 *)0x06064D58) = 0;
  s1st_dsp_job_chain(0x33,0x6064d44,0);
  (*(volatile u32 *)0x06064D60) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  (*(volatile u32 *)0x06064D60) = (*(volatile u32 *)0x06064D60) + 0x400;
  (*(volatile u32 *)0x06064D5C) = s1st_tex_addr(0x1d);
  (*(volatile u32 *)0x06064D64) = s1st_tex_addr(0);
  (*(volatile u32 *)0x06064D64) = (*(volatile u32 *)0x06064D64) + 0x1800;
  (*(volatile u32 *)0x06064D68) = 0x400;
  (*(volatile u32 *)0x06064D6C) = 3;
  (*(volatile u32 *)0x06064D70) = 0;
  s1st_dsp_job_chain(0x33,0x6064d5c,0);
  (*(volatile u32 *)0x060622F0) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  s1st_dsp_job_chain(0x22,0x60622c0,0);
  (*(volatile u32 *)0x06064D78) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  (*(volatile u32 *)0x06064D74) = s1st_tex_addr(0x20);
  (*(volatile u32 *)0x06064D7C) = s1st_tex_addr(1);
  (*(volatile u32 *)0x06064D7C) = (*(volatile u32 *)0x06064D7C) + 0xa00;
  (*(volatile u32 *)0x06064D80) = 0x100;
  (*(volatile u32 *)0x06064D84) = 3;
  (*(volatile u32 *)0x06064D88) = 0;
  s1st_dsp_job_chain(0x33,0x6064d74,0);
  (*(volatile u32 *)0x06064D90) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  (*(volatile u32 *)0x06064D90) = (*(volatile u32 *)0x06064D90) + 0x200;
  (*(volatile u32 *)0x06064D8C) = s1st_tex_addr(0x1f);
  (*(volatile u32 *)0x06064D94) = s1st_tex_addr(1);
  (*(volatile u32 *)0x06064D94) = (*(volatile u32 *)0x06064D94) + 0xc00;
  (*(volatile u32 *)0x06064D98) = 0x200;
  (*(volatile u32 *)0x06064D9C) = 3;
  (*(volatile u32 *)0x06064DA0) = 0;
  s1st_dsp_job_chain(0x33,0x6064d8c,0);
  (*(volatile u32 *)0x06064DA4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606237E)));
  (*(volatile u32 *)0x06064DA4) = (*(volatile u32 *)0x06064DA4) + 0x200;
  (*(volatile u32 *)0x06064DA8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  (*(volatile u32 *)0x06064DAC) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062380)));
  (*(volatile u32 *)0x06064DAC) = (*(volatile u32 *)0x06064DAC) + 0x200;
  (*(volatile u32 *)0x06064DB0) = 0x300;
  (*(volatile u32 *)0x06064DB4) = 2;
  (*(volatile u32 *)0x06064DB8) = 0;
  s1st_dsp_job_chain(0x33,0x6064da4,0);
  s1st_dsp_job_new(0x11,0x60622fc,FN(0x060608C8),1);
  (*(volatile u32 *)0x06062354) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  s1st_dsp_job_chain(0x22,0x6062324,0);
  (*(volatile u32 *)0x0606563C) = s1st_tex_addr(0x21);
  (*(volatile u32 *)0x06065640) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062368)));
  (*(volatile u32 *)0x06065644) = s1st_tex_addr(0x22);
  (*(volatile u32 *)0x06065648) = 0x400;
  (*(volatile u32 *)0x0606564C) = 1;
  (*(volatile u32 *)0x06065650) = 0;
  s1st_dsp_job_chain(0x33,0x606563c,0);
  return;
}

