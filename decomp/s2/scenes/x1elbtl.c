/* X1ELBTL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_C9F4 ((s32 (*)())FN1ST(0x0600C9F4))
#define s1st_tex_free ((s32 (*)())FN1ST(0x060139F8))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FC20 ((s32 (*)())FN(0x0605FC20))
#define f_060613D8 ((s32 (*)())FN(0x060613D8))
undefined4 f_0605E108(void);
int f_0605E15C(void);
void f_0605E1B8(void);
void f_0605E93C(void);
int f_0605E968(void);
void f_0605EA9C(void);
void f_0605EF74(int param_1);
void f_0605EFE0(void);
void f_0605F00C(void);
void f_0605F19C(void);
void f_0605F3DC(void);
void f_0605F84C(void);
void f_060602BC(void);

ORIG(0x0605E108) undefined4 f_0605E108(void)
{
  undefined4 uVar1;
  int iVar2;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    uVar1 = f_0605E15C();
    return uVar1;
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    uVar1 = ((s32 (*)())f_060602BC)();
    return uVar1;
  }
  iVar2 = f_060613D8(0x87);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  return 0;
}

ORIG(0x0605E15C) int f_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_set(0x81c);
  f_0605F00C();
  f_0605F19C();
  f_0605F3DC();
  f_0605F84C();
  f_0605FC20();
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1B8) void f_0605E1B8(void)
{
  (*(volatile u16 *)0x06064654) = 0;
  (*(volatile u32 *)0x06064670) = 0;
  (*(volatile u16 *)0x06063728) = 0xbdef;
  (*(volatile u16 *)0x0606372A) = 0xbdef;
  (*(volatile u16 *)0x0606372C) = 0xbdef;
  (*(volatile u16 *)0x0606372E) = 0xbdef;
  (*(volatile u32 *)0x0606467C) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063734) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0606467C),8,8,2,0x6063728,-1);
  s1st_task_add(FN(0x0605E24C),0x100);
  s1st_task_add(FN(0x0605E93C),0);
  return;
}

ORIG(0x0605E93C) void f_0605E93C(void)
{
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    s1st_dma_copy((*(volatile u32 *)0x06063734),0x6063728,8);
  }
  return;
}

ORIG(0x0605E968) int f_0605E968(void)
{
  int iVar1;
  int pipe_r0;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 5) {
    pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x245);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0605EA9C) void f_0605EA9C(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  int *piVar7;
  int *piVar8;
  
  (*(volatile u16 *)0x06062C3C) = (undefined2)((*(volatile s32 *)0x06064244) >> 3);
  (*(volatile u16 *)0x06062C3A) = 0x28;
  (*(volatile u16 *)0x06062C50) = (undefined2)((*(volatile s32 *)0x06064650) >> 3);
  if ((*(volatile s8 *)0x06063720) == -1) {
    iVar1 = s1st_rand_n(100);
    if (4 < iVar1) goto LAB_0605eb08;
    x022_flash(3);
    cVar3 = '\0';
  }
  else {
    (*(volatile s8 *)0x06063720) = (*(volatile s8 *)0x06063720) + '\x01';
    cVar3 = -1;
    if ((uint)(int)(*(volatile s8 *)0x06063720) <= (*(volatile u32 *)0x06064678)) goto LAB_0605eb08;
  }
  (*(volatile s8 *)0x06063720) = cVar3;
LAB_0605eb08:
  iVar1 = 0;
  s1st_15676();
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  piVar6 = (int *)0x6063740;
  (*(uint * *)((u8 *)pipe_frame + 0xC)) = (uint *)&(*(volatile u8 *)0x06063750);
  piVar8 = (int *)&(*(volatile u32 *)0x06063744);
  piVar7 = (int *)&(*(volatile u32 *)0x06063748);
  do {
    if (*piVar6 != 0) {
      s1st_15676();
      s1st_slTranslate(*piVar6,*piVar8,*piVar7);
      iVar2 = s1st_rand16();
      s1st_09A64((s16)((int)(short)iVar2));
      iVar2 = s1st_rand16();
      s1st_09ADC((s16)((int)(short)iVar2));
      if ((int)(*(volatile s8 *)0x06063720) == piVar6[10]) {
        s1st_slTranslate(-*piVar6,-*piVar8,-*piVar7);
        s1st_slScale((*(volatile u32 *)0x06064658),(*(volatile u32 *)0x06064658),(*(volatile u32 *)0x06064658));
        s1st_slTranslate(*piVar6,*piVar8,*piVar7);
      }
      s1st_slCalcPoint(0,0,piVar6[3],(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
      s1st_15650();
      (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) - ((int)(*(*(uint * *)((u8 *)pipe_frame + 0xC)) + (uint)((*(*(uint * *)((u8 *)pipe_frame + 0xC)) & 0x80000000) != 0)) >> 1);
      iVar2 = s1st_C9F4((int)((undefined1 *)((u8 *)pipe_frame + 0x0)),(int)(piVar6 + 5));
      piVar6[9] = iVar2;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) + *(*(uint * *)((u8 *)pipe_frame + 0xC));
      s1st_C9F4((int)((undefined1 *)((u8 *)pipe_frame + 0x0)),(int)(piVar6 + 7));
    }
    iVar1 = iVar1 + 1;
    piVar8 = piVar8 + 0xb;
    piVar7 = piVar7 + 0xb;
    piVar6 = piVar6 + 0xb;
    (*(uint * *)((u8 *)pipe_frame + 0xC)) = (*(uint * *)((u8 *)pipe_frame + 0xC)) + 0xb;
  } while (iVar1 < 0x40);
  iVar1 = 0;
  s1st_15650();
  piVar6 = (int *)0x6064250;
  do {
    iVar2 = *piVar6;
    if (iVar2 != 0) {
      iVar4 = piVar6[1];
      (*(volatile u16 *)0x06062C40) = (undefined2)*(undefined4 *)(iVar2 + 0x14);
      (*(volatile u16 *)0x06062C42) = (undefined2)*(undefined4 *)(iVar2 + 0x18);
      (*(volatile u16 *)0x06062C44) = (undefined2)*(undefined4 *)(iVar4 + 0x14);
      (*(volatile u16 *)0x06062C46) = (undefined2)*(undefined4 *)(iVar4 + 0x18);
      (*(volatile u16 *)0x06062C48) = (undefined2)*(undefined4 *)(iVar4 + 0x1c);
      (*(volatile u16 *)0x06062C4A) = (undefined2)*(undefined4 *)(iVar4 + 0x20);
      (*(volatile u16 *)0x06062C4C) = (undefined2)*(undefined4 *)(iVar2 + 0x1c);
      (*(volatile u16 *)0x06062C4E) = (undefined2)*(undefined4 *)(iVar2 + 0x20);
      uVar5 = *(int *)(iVar2 + 0x24) + *(int *)(iVar4 + 0x24);
      s1st_05544(0x6062c34,((int)(uVar5 + ((uVar5 & 0x80000000) != 0)) >> 1) + 0x800000);
    }
    iVar1 = iVar1 + 1;
    piVar6 = piVar6 + 4;
  } while (iVar1 < 0x40);
  return;
}

ORIG(0x0605EF74) void f_0605EF74(int param_1)
{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)0x6064250;
  iVar2 = 0;
  do {
    if (puVar1[3] == param_1) {
      if ((undefined4 *)*puVar1 != (undefined4 *)0x0) {
        *(undefined4 *)*puVar1 = 0;
      }
      if ((undefined4 *)puVar1[1] != (undefined4 *)0x0) {
        *(undefined4 *)puVar1[1] = 0;
      }
      *puVar1 = 0;
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 4;
  } while (iVar2 < 0x40);
  s1st_task_remove(FN(0x0605EFE0));
  s1st_task_remove(FN(0x0605EA9C));
  s1st_tex_free((*(volatile u32 *)0x06064240));
  s1st_tex_free((*(volatile u32 *)0x06064668));
  return;
}

ORIG(0x0605EFE0) void f_0605EFE0(void)
{
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    s1st_dma_copy((*(volatile u32 *)0x06064650),0x6064660,0x10);
  }
  return;
}

ORIG(0x0605F00C) void f_0605F00C(void)
{
  undefined2 *puVar1;
  
  x022_load_char_sprites(0x6062c9c,0x260000);
  x022_actor_set_pos(0x3e,0x4400000,0x5b00000);
  x022_actor_set_pos(0x3f,0x4500000,0x5900000);
  x022_actor_set_pos(0x40,0x4500000,0x5700000);
  x022_actor_set_pos(0x41,0x4400000,0x5500000);
  x022_actor_set_pos(0x42,0x3e00000,0x5b00000);
  x022_actor_set_pos(0x43,0x3d00000,0x5900000);
  x022_actor_set_pos(0x44,0x3d00000,0x5700000);
  x022_actor_set_pos(0x45,0x3e00000,0x5500000);
  x022_actor_set_pos(0x47,0x4300000,0x5d00000);
  x022_actor_set_pos(0x48,0x3f00000,0x5d00000);
  s1st_load_wait();
  x022_actors_add(0x6062c54);
  x022_actor_set_pos(0x14,0x4100000,0xcf0000);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x73af;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x41b0000,-1,0x2050000,0);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x2370000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

ORIG(0x0605F19C) void f_0605F19C(void)
{
  int iVar1;
  
  x022_actor_wait_move(0x14);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x47,0x80);
  x022_actor_set_anim(0x14,1);
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x20,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3f00000,0x2370000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4300000,0x2370000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4500000,0x2370000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x20,0);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x3d);
  x022_actors_face_each_other(0x15,0x20);
  x022_wait(10);
  x022_actor_turn_to(0x14,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x20,0);
  x022_wait(5);
  x022_camera_set_speed(0x100000,0x80000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2e7;
  x022_camera_move(0x4100000,-1,0x5780000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_actor_boing(0x48,1);
  x022_actor_wait_script(0x48);
  x022_say(0x48,0x80);
  s1st_sound_cmd(0xf0);
  x022_actor_run_script_tgt(0x3e,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x3f,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x40,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x41,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x42,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x43,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x44,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x45,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x47,0x1004a,0x6061968);
  x022_actor_run_script_tgt(0x48,0x1004a,0x6061968);
  return;
}

ORIG(0x0605F3DC) void f_0605F3DC(void)
{
  bool bVar1;
  word *pwVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  s1st_sound_cmd(0x11);
  x022_actor_run_script(0x49,0x6062ca8);
  x022_actor_run_script(0x4a,0x6062eb0);
  x022_actor_run_script(0x4c,0x60630a0);
  s1st_task_add(FN(0x0605E968),0x100);
  pwVar2 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xbbc0;
  *pwVar2 = 0xf6aa;
  x022_wait(0x5a);
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  *(*(u16 *volatile *)0x0603CA80) = 0xec00;
  *(*(u16 *volatile *)0x0603CA20) = 0xec00;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_actor_get(0x4a);
  iVar5 = *(int *)(iVar3 + 0x14);
  iVar3 = x022_actor_get(0x4a);
  iVar4 = *(int *)(iVar3 + 0x10);
  iVar3 = x022_actor_get(0x4a);
  x022_camera_move(*(int *)(iVar3 + 0xc) << 0x10,iVar4 << 0x10,iVar5 << 0x10,0);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x900;
  bVar1 = true;
  while( true ) {
    iVar3 = x022_actor_get(0x49);
    if (((*(int *)(iVar3 + 0x54) == 0) &&
        (iVar3 = x022_actor_get(0x4a), *(int *)(iVar3 + 0x54) == 0)) &&
       (iVar3 = x022_actor_get(0x4c), *(int *)(iVar3 + 0x54) == 0)) {
      iVar3 = x022_actor_get(0x4a);
      (*(u16 *volatile *)0x0603CA80)[1] = *(short *)(iVar3 + 8) + 0x800;
      iVar3 = x022_camera_obj();
      iVar4 = x022_actor_get(0x4a);
      *(undefined4 *)(iVar3 + 0xc) = *(undefined4 *)(iVar4 + 0xc);
      iVar3 = x022_camera_obj();
      iVar4 = x022_camera_obj();
      *(undefined4 *)(iVar3 + 0x3c) = *(undefined4 *)(iVar4 + 0xc);
      iVar3 = x022_camera_obj();
      iVar4 = x022_actor_get(0x4a);
      *(int *)(iVar3 + 0x10) =
           (int)(*(uint *)(iVar4 + 0x10) + (uint)((*(uint *)(iVar4 + 0x10) & 0x80000000) != 0)) >> 1
      ;
      iVar3 = x022_camera_obj();
      iVar4 = x022_camera_obj();
      *(undefined4 *)(iVar3 + 0x40) = *(undefined4 *)(iVar4 + 0x10);
      iVar3 = x022_camera_obj();
      iVar4 = x022_actor_get(0x4a);
      *(undefined4 *)(iVar3 + 0x14) = *(undefined4 *)(iVar4 + 0x14);
      iVar3 = x022_camera_obj();
      iVar4 = x022_camera_obj();
      *(undefined4 *)(iVar3 + 0x44) = *(undefined4 *)(iVar4 + 0x14);
    }
    else if (bVar1) {
      x022_camera_set_speed(0x30000,0x10000);
      pwVar2 = (*(u16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA80)[10] = 0x800;
      pwVar2[1] = 0x2e7;
      x022_camera_move(0x4100000,0,0x5780000,1);
      bVar1 = false;
    }
    iVar3 = x002_flag_test(0x200);
    if ((iVar3 == 0) &&
       (((iVar3 = x022_actor_get(0x49), *(int *)(iVar3 + 0x54) == 1 ||
         (iVar3 = x022_actor_get(0x4a), *(int *)(iVar3 + 0x54) == 1)) ||
        (iVar3 = x022_actor_get(0x4c), *(int *)(iVar3 + 0x54) == 1)))) {
      iVar3 = x022_actor_get(0x3e);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x3f);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x40);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x41);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x42);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x43);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x44);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      iVar3 = x022_actor_get(0x45);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      x022_actor_walk_to(0x41,0x4500000,0x5500000);
      x022_actor_walk_to(0x45,0x3d00000,0x5500000);
      x022_wait(3);
      x022_actor_walk_to(0x40,0x4600000,0x5700000);
      x022_actor_walk_to(0x44,0x3c00000,0x5700000);
      x022_wait(3);
      x022_actor_walk_to(0x3f,0x4600000,0x5900000);
      x022_actor_walk_to(0x43,0x3c00000,0x5900000);
      x022_wait(3);
      x022_actor_walk_to(0x3e,0x4500000,0x5b00000);
      x022_actor_walk_to(0x42,0x3d00000,0x5b00000);
      x002_flag_set(0x200);
    }
    iVar3 = x022_actor_get(0x49);
    if (((*(int *)(iVar3 + 0x54) == 1) &&
        (iVar3 = x022_actor_get(0x4a), *(int *)(iVar3 + 0x54) == 1)) &&
       (iVar3 = x022_actor_get(0x4c), *(int *)(iVar3 + 0x54) == 1)) break;
    s1st_wait_frames(1);
  }
  s1st_task_remove(FN(0x0605E968));
  x022_wait(0x3c);
  x022_actor_run_script(0x3e,0x6061964);
  x022_actor_run_script(0x3f,0x6061964);
  x022_actor_run_script(0x40,0x6061964);
  x022_actor_run_script(0x41,0x6061964);
  x022_actor_run_script(0x42,0x6061964);
  x022_actor_run_script(0x43,0x6061964);
  x022_actor_run_script(0x44,0x6061964);
  x022_actor_run_script(0x45,0x6061964);
  x022_actor_run_script(0x47,0x6061964);
  x022_actor_run_script(0x48,0x6061964);
  iVar3 = x022_actor_get(0x3e);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x3f);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x40);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x41);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x42);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x43);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x44);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x45);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x47);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  iVar3 = x022_actor_get(0x48);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x022_actor_set_anim(0x48,3);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  return;
}

ORIG(0x0605F84C) void f_0605F84C(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = x022_actor_get(0x4a);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x4d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(0x4a);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x4b,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_hop(0x4d,3);
  x022_actor_walk_to(0x4d,0x4100000,0x5a00000);
  x022_actor_wait_move(0x4d);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  iVar2 = 0x100;
  x022_say(0x4d,0x100);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_wait(10);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(0xf);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  x022_say(0x4d,0x100);
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x4d,0x49);
  x022_wait(0x14);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  x022_wait(10);
  x022_say(0x4d,0x100);
  x022_wait(10);
  x022_actor_turn_to(0x4d,-0x8000);
  x022_wait(0x14);
  x022_say_keep(0x4d,0x80);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x73af;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_follow(0x14,0);
  iVar3 = x022_ask_yes_no(0x14,-1);
  if (iVar3 == 0) {
    x022_wait(0x1e);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x2e7;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_move(0x4100000,-1,0x5780000,0);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x96e;
    iVar2 = 0x80;
  }
  else {
    x022_wait(0x1e);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x2e7;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_move(0x4100000,-1,0x5780000,0);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  x022_say(0x4d,iVar2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_say(0x4d,0x80);
  iVar2 = x022_actor_get(0x49);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3f00000,0x5800000);
  x022_actor_wait_move(0x49);
  x022_actor_set_anim(0x49,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x49);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_turn_toward(0x49,0x4d);
  x022_say(0x49,0x80);
  x022_actor_boing(0x4d,1);
  x022_actor_wait_script(0x4d);
  x022_wait(10);
  x022_actor_turn_toward(0x4d,0x49);
  x022_actor_set_anim(0x4d,3);
  x022_actor_wait_anim(0x4d);
  x022_actor_turn_to(0x4d,-0x8000);
  x022_say(0x4d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x4d,4);
  x022_actor_wait_anim(0x4d);
  x022_say(0x4d,0x80);
  x022_wait(0x14);
  x022_actor_hop(0x4d,3);
  x022_actor_walk_to(0x4d,0x4100000,0x5700000);
  x022_actor_wait_move(0x4d);
  x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x4b);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x4a,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  s1st_task_add(FN(0x0605E968),0x100);
  x022_actor_run_script(0x49,0x6063290);
  x022_wait(10);
  x022_actor_run_script(0x4c,0x6063290);
  x022_wait(0x14);
  x022_actor_run_script(0x4a,0x6063290);
  x022_wait(0x78);
  s1st_task_remove(FN(0x0605E968));
  x022_wait(0x28);
  return;
}

ORIG(0x060602BC) void f_060602BC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x606337c,0x260000);
  s1st_load_wait();
  x022_actors_add(0x6063334);
  x022_actor_set_pos(0x14,0x4100000,0x5100000);
  x022_actor_set_pos(0x3d,0x4500000,0x5100000);
  x022_actor_run_script_arg(0x14,0,0x606197c);
  x022_actor_turn_to(0x3d,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7d19;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_follow(0x14,0);
  x022_wait(10);
  x022_actor_run_script(0x14,0x6061964);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_to(0x20,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4300000,0x4f00000);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,1);
  (*(volatile u32 *)0x06023B04) = 0x97e;
  x022_say(0x20,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x20);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say_keep(0x15,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
  }
  else {
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x002_prefetch_exit(4);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4100000,0x5100000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4100000,0x5100000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4100000,0x5100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_turn_to(0x14,0);
  x022_wait(10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x7d00000);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x1000;
  x022_camera_set_speed(0x40000,0x20000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_move(0x4100000,-1,0x5d80000,1);
  x022_wait(0x1e);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_clear_words ((s32 (*)())FN1ST(0x0601706C))
#define f_0605ED34 ((s32 (*)())FN(0x0605ED34))
#define f_0606123C ((s32 (*)())FN(0x0606123C))
#define f_06061470 ((s32 (*)())FN(0x06061470))
#undef f_0605FC20
void f_0605E24C(void);
void f_0605E990(void);
void f_0605FC20(void);

ORIG(0x0605E24C) void f_0605E24C(void)
{
  short sVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  ushort uVar6;
  uint uVar7;
  ushort uVar8;
  undefined4 uVar9;
  uint uVar10;
  uint uVar11;
  
  uVar11 = 0;
  uVar6 = 0;
  if ((*(volatile u16 *)0x06064654) == 0) {
    return;
  }
  if ((*(volatile u32 *)0x06064670) == 0) {
    do {
      if (((*(volatile u8 *)0x06063732) == uVar11) || ((*(volatile u8 *)0x06063733) == uVar11)) {
        switch(uVar11) {
        case 0:
          f_0606123C(0,0x10,2,8);
          f_0606123C(1,0x10,4,4);
          f_0606123C(1,0x10,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x10,0x6061990);
          uVar9 = 0x4000;
          break;
        case 1:
          f_0606123C(0,0x69,2,8);
          f_0606123C(1,0x69,4,4);
          f_0606123C(1,0x69,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x69,0x6061990);
          uVar9 = 0x4001;
          break;
        case 2:
          f_0606123C(0,0x66,2,8);
          f_0606123C(1,0x66,4,4);
          f_0606123C(1,0x66,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x66,0x6061990);
          uVar9 = 0x4002;
          break;
        case 3:
          f_0606123C(0,0x68,2,8);
          f_0606123C(1,0x68,4,4);
          f_0606123C(1,0x68,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x68,0x6061990);
          uVar9 = 0x4003;
          break;
        case 4:
          f_0606123C(0,0x67,2,8);
          f_0606123C(1,0x67,4,4);
          f_0606123C(1,0x67,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x67,0x6061990);
          uVar9 = 0x4004;
          break;
        case 5:
          f_0606123C(0,0x65,2,8);
          f_0606123C(1,0x65,4,4);
          f_0606123C(1,0x65,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x65,0x6061990);
          uVar9 = 0x4005;
          break;
        default:
          goto switchD_0605e2ac_default;
        }
        f_06061470(uVar9,0x60619b0);
      }
switchD_0605e2ac_default:
      uVar11 = uVar11 + 1;
    } while ((int)uVar11 < 6);
    (*(volatile u32 *)0x06064670) = 1;
    (*(volatile u8 *)0x06063730) = 1;
  }
  if ((*(volatile u16 *)0x06064654) < 10) {
    if (0xa0 < (*(volatile u32 *)0x06064670)) goto switchD_0605e578_default;
    switch((*(volatile u16 *)0x06064654)) {
    case 1:
      uVar10 = 0xbde0;
      uVar11 = (uint)((ulonglong)(*(volatile u32 *)0x06064670) * (ulonglong)(*(volatile u32 *)0x0605E248) >> 0x23) + 0xf;
      break;
    case 2:
      uVar10 = 0xbc0f;
      uVar11 = ((uint)((ulonglong)(*(volatile u32 *)0x06064670) * (ulonglong)(*(volatile u32 *)0x0605E248) >> 0x23) + 0xf) * 0x20;
      break;
    case 3:
      uVar11 = ((uint)((ulonglong)(*(volatile u32 *)0x06064670) * (ulonglong)(*(volatile u32 *)0x0605E248) >> 0x23) + 0xf) * 0x400;
      uVar10 = 0x81ef;
      break;
    case 4:
      uVar10 = (uint)((ulonglong)(*(volatile u32 *)0x06064670) * (ulonglong)(*(volatile u32 *)0x0605E248) >> 0x23) + 0xf;
      uVar7 = 0xbc00;
      uVar11 = uVar10 * 0x20;
      goto LAB_0605e504;
    case 5:
      uVar10 = (uint)((ulonglong)(*(volatile u32 *)0x06064670) * (ulonglong)(*(volatile u32 *)0x0605E248) >> 0x23) + 0xf;
      uVar11 = uVar10 * 0x400;
      uVar7 = 0x81e0;
LAB_0605e504:
      uVar11 = uVar11 | uVar10 | uVar7;
      goto switchD_0605e578_default;
    case 6:
      iVar4 = (uint)((ulonglong)(*(volatile u32 *)0x06064670) * (ulonglong)(*(volatile u32 *)0x0605E248) >> 0x23) + 0xf;
      uVar11 = iVar4 * 0x400 | iVar4 * 0x20 | 0x8000U | 0xf;
    default:
      goto switchD_0605e578_default;
    }
    uVar11 = uVar11 | uVar10;
    goto switchD_0605e578_default;
  }
  if (99 < (*(volatile u16 *)0x06064654)) {
    uVar11 = 0;
    do {
      if (((*(volatile u8 *)0x06063732) == uVar11) || ((*(volatile u8 *)0x06063733) == uVar11)) {
        switch(uVar11) {
        case 0:
          f_0606123C(1,0x10,2,8);
          f_0606123C(0,0x10,4,4);
          f_0606123C(0,0x10,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x10,0x606339c);
          uVar9 = 0x4000;
          break;
        case 1:
          f_0606123C(1,0x69,2,8);
          f_0606123C(0,0x69,4,4);
          f_0606123C(0,0x69,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x69,0x606339c);
          uVar9 = 0x4001;
          break;
        case 2:
          f_0606123C(1,0x66,2,8);
          f_0606123C(0,0x66,4,4);
          f_0606123C(0,0x66,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x66,0x606339c);
          uVar9 = 0x4002;
          break;
        case 3:
          f_0606123C(1,0x68,2,8);
          f_0606123C(0,0x68,4,4);
          f_0606123C(0,0x68,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x68,0x606339c);
          uVar9 = 0x4003;
          break;
        case 4:
          f_0606123C(1,0x67,2,8);
          f_0606123C(0,0x67,4,4);
          f_0606123C(0,0x67,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x67,0x606339c);
          uVar9 = 0x4004;
          break;
        case 5:
          f_0606123C(1,0x65,2,8);
          f_0606123C(0,0x65,4,4);
          f_0606123C(0,0x65,6,(u16)((*(volatile u32 *)0x06063734) >> 3 & 0xffff));
          f_06061470(0x65,0x606339c);
          uVar9 = 0x4005;
          break;
        default:
          goto switchD_0605e6c6_default;
        }
        f_06061470(uVar9,0x60633bc);
      }
switchD_0605e6c6_default:
      uVar11 = uVar11 + 1;
    } while ((int)uVar11 < 6);
    (*(volatile u32 *)0x06064670) = 0;
    (*(volatile u8 *)0x06063730) = 0;
    (*(volatile u16 *)0x06064654) = 0;
    s1st_task_remove(FN(0x0605E24C));
    s1st_task_remove(FN(0x0605E93C));
    s1st_tex_free((*(volatile u32 *)0x0606467C));
    goto switchD_0605e578_default;
  }
  iVar3 = s1st_rand16();
  iVar4 = iVar3;
  if (iVar3 < 0) {
    iVar4 = iVar3 + 0xf;
  }
  uVar10 = iVar3 + (iVar4 >> 4) * -0x10 & 0xff;
  sVar1 = (short)uVar10;
  switch((*(volatile u16 *)0x06064654)) {
  case 0xb:
    uVar11 = uVar10 << 10 | uVar10 << 5 | 0x8000 | uVar10 + 0x10;
    uVar6 = (0x1f - sVar1) * 0x400 | (0x1f - sVar1) * 0x20 | 0x8000U | 0x1f;
    goto switchD_0605e578_default;
  case 0xc:
    uVar11 = uVar10 << 10 | (uVar10 + 0x10) * 0x20 | 0x8000;
    uVar5 = 0x1f - sVar1;
    uVar8 = 0x83e0;
    uVar6 = uVar5 * 0x400;
    goto LAB_0605e610;
  case 0xd:
    uVar11 = (uVar10 + 0x10) * 0x400 | uVar10 << 5 | 0x8000;
    uVar5 = 0x1f - sVar1;
    uVar6 = uVar5 * 0x20;
    uVar8 = 0xfc00;
LAB_0605e610:
    uVar11 = uVar11 | uVar10;
    uVar6 = uVar6 | uVar5 | uVar8;
    goto switchD_0605e578_default;
  case 0xe:
    uVar11 = uVar10 << 10 | (uVar10 + 0x10) * 0x20 | 0x8000 | uVar10 + 0x10;
    uVar5 = 0x83ff;
    uVar6 = (0x1f - sVar1) * 0x400;
    break;
  case 0xf:
    uVar11 = (uVar10 + 0x10) * 0x400 | uVar10 << 5 | 0x8000 | uVar10 + 0x10;
    uVar5 = 0xfc1f;
    uVar6 = (0x1f - sVar1) * 0x20;
    break;
  case 0x10:
    uVar11 = (uVar10 + 0x10) * 0x400 | (uVar10 + 0x10) * 0x20 | 0x8000 | uVar10;
    uVar6 = 0x1f - sVar1;
    uVar5 = 0xffe0;
    break;
  default:
    goto switchD_0605e578_default;
  }
  uVar6 = uVar6 | uVar5;
switchD_0605e578_default:
  if ((*(volatile u32 *)0x06064670) != 0) {
    if ((*(volatile u16 *)0x06064654) < 10) {
      (*(volatile u32 *)0x06064670) = (*(volatile u32 *)0x06064670) + (*(volatile u8 *)0x06063730);
      if (0xa0 < (*(volatile u32 *)0x06064670)) {
        (*(volatile u32 *)0x06064670) = 1;
        (*(volatile u8 *)0x06063730) = (*(volatile u8 *)0x06063730) + 4;
        if (0x14 < (*(volatile u8 *)0x06063730)) {
          (*(volatile u16 *)0x06064654) = (*(volatile u16 *)0x06064654) + 10;
        }
      }
    } else {
      (*(volatile u16 *)0x06064660) = uVar6;
      (*(volatile u16 *)0x06064662) = uVar6;
      (*(volatile u16 *)0x06064664) = uVar6;
      (*(volatile u16 *)0x06064666) = uVar6;
    }
    (*(volatile u16 *)0x06063728) = (undefined2)uVar11;
    (*(volatile u16 *)0x0606372A) = (undefined2)uVar11;
    (*(volatile u16 *)0x0606372C) = (undefined2)uVar11;
    (*(volatile u16 *)0x0606372E) = (undefined2)uVar11;
  }
  return;
}

ORIG(0x0605E990) void f_0605E990(void)
{
  s1st_clear_words(0x6063740,0x2c0);
  s1st_clear_words(0x6064250,0x100);
  (*(volatile u16 *)0x06064660) = 0xbdef;
  (*(volatile u16 *)0x06064664) = 0xbdef;
  (*(volatile u16 *)0x06064666) = 0xbdef;
    (*(volatile u16 *)0x06064668) = 0xbdef;
  (*(volatile u32 *)0x06064658) = 0x10c00;
  (*(volatile u32 *)0x060629D0) = 0;
  (*(volatile u32 *)0x060629D4) = 0;
  (*(volatile u32 *)0x060629D8) = 0;
  (*(volatile u32 *)0x06064240) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064244) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06064240),0x40,0x20,1,0x60619d0,-1);
  (*(volatile u32 *)0x06064668) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06064650) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06064668),8,8,2,0x6064660,-1);
  (*(volatile u8 *)0x06064674) = 0;
  (*(volatile u32 *)0x06064678) = 0;
  s1st_task_add(FN(0x0605EFE0),0);
  s1st_task_add(FN(0x0605EA9C),0x100);
  return;
}

ORIG(0x0605FC20) void f_0605FC20(void)
{
  /* funcdiff: --stub 060701E0=0,06070168=0,060703F0=0,060703E4=0,060701B0=0,060701A4=0,060701EC=0,06070210=0,060701F8=0,0607021C=0,060701BC=0,06070180=0,06070204=0,0607024C=0,0607027C=0,06070264=0,06070288=0,06070354=0,060700E4=0,06070120=0,06070000=0 --nargs 060701E0=2,06070168=2,060703F0=3,060703E4=3,060701B0=2,060701A4=3,060701EC=2,06070210=2,060701F8=2,0607021C=1,060701BC=1,06070180=1,06070204=2,0607024C=2,0607027C=4,06070264=2,06070288=0,06070354=3,060700E4=2,06070120=3,06070000=1 --per-frame 06064654=000B --steps 2000000 */
  /* cutscene: X022 exports stubbed with their real argument counts; the wait for the task's flag at 06064654 is answered per frame */
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  word *pwVar1;
  dword dVar2;
  int iVar3;
  dword *pdVar4;
  
  pdVar4 = ((dword *)((u8 *)pipe_frame + 0x0));
  x022_actor_boing(0x47,1);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_wait_script(0x41);
  x022_actor_run_script_arg(0x47,-0x6000,0x606197c);
  x022_actor_run_script_arg(0x3e,-0x6000,0x606197c);
  x022_actor_run_script_arg(0x3f,-0x5000,0x606197c);
  x022_actor_run_script_arg(0x40,-0x5000,0x606197c);
  x022_actor_turn_to(0x41,-0x5000);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_boing(0x45,1);
  x022_actor_wait_script(0x45);
  x022_wait(10);
  x022_actor_run_script_arg(0x48,-0x6000,0x606197c);
  x022_actor_run_script_arg(0x42,-0x6000,0x606197c);
  x022_actor_run_script_arg(0x43,-0x6000,0x606197c);
  x022_actor_run_script_arg(0x44,-0x6000,0x606197c);
  x022_actor_turn_to(0x45,-0x5000);
  f_0605E1B8();
  (*(volatile u8 *)0x06063732) = 2;
  (*(volatile u8 *)0x06063733) = 3;
  (*(volatile u16 *)0x06064654) = 3;
  s1st_sound_cmd(6);
  x022_fade_color(-0x20,-0x20,-0x20);
  x022_camera_set_speed(0xc0000,0x60000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x2000;
  pwVar1[1] = 0xe000;
  x022_camera_move(0x31b0000,-1,0x5720000,1);
  x022_camera_wait();
  x022_wait(0x14);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe340000;
  x022_wait(0x1e);
  x022_actor_run_script(0x47,0x6061964);
  x022_actor_run_script(0x48,0x6061964);
  x022_actor_run_script(0x3e,0x6061964);
  x022_actor_run_script(0x3f,0x6061964);
  x022_actor_run_script(0x40,0x6061964);
  x022_actor_run_script(0x41,0x6061964);
  x022_actor_run_script(0x42,0x6061964);
  x022_actor_run_script(0x43,0x6061964);
  x022_actor_run_script(0x44,0x6061964);
  x022_actor_run_script(0x45,0x6061964);
  x022_camera_set_speed(0x180000,0xc0000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x6000;
  pwVar1[1] = 0x2000;
  x022_camera_move(0x4fe0000,-1,0x5710000,1);
  x022_camera_wait();
  x022_wait(0xf);
  x022_camera_set_speed(0x240000,0x120000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x6000;
  *pwVar1 = 0xf266;
  pwVar1[1] = 0xdc74;
  *(dword *)(pwVar1 + 2) = 0xfd5a0000;
  x022_camera_move(0x3b10000,-1,0x58c0000,1);
  x022_camera_wait();
  while ((*(volatile u16 *)0x06064654) < 0xb) {
    s1st_wait_frames(1);
  }
  ((dword *)((u8 *)pipe_frame + 0x0))[0] = 0x3500000;
  ((dword *)((u8 *)pipe_frame + 0x0))[1] = 0xff880000;
  ((dword *)((u8 *)pipe_frame + 0x0))[2] = 0x5300000;
  ((dword *)((u8 *)pipe_frame + 0x0))[3] = 0x3d00000;
  ((dword *)((u8 *)pipe_frame + 0x0))[4] = 0xffd80000;
  ((dword *)((u8 *)pipe_frame + 0x0))[5] = 0x5500000;
  ((dword *)((u8 *)pipe_frame + 0x0))[6] = 0x4d00000;
  ((dword *)((u8 *)pipe_frame + 0x0))[7] = 0xff880000;
  ((dword *)((u8 *)pipe_frame + 0x0))[8] = 0x5300000;
  (*(volatile u32 *)0x06064658) = 0x11000;
  f_0605E990();
  s1st_sound_cmd(0x260);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x46,0x3e00000,0x5500000);
  x022_actor_set_anim(0x46,0);
  x022_actor_run_script(0x46,0x60632ec);
  x022_actor_sprite_mode(0x45,1);
  iVar3 = 0;
  do {
    dVar2 = f_0605ED34(((dword *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0x0)) + 3,((dword *)((u8 *)pipe_frame + 0x0)) + 6,3,7,0x18);
    ((dword *)((u8 *)pipe_frame + 0x0))[iVar3 + 9] = dVar2;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 3);
  x022_wait(10);
  x022_actor_run_script_tgt(0x48,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x3f,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x41,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x42,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x44,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x3e,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x40,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x48,0x10046,0x6061968);
  x022_actor_run_script_tgt(0x43,0x10046,0x6061968);
  x022_say_face(0x1046,0x80,0x87);
  x022_wait(0x14);
  x022_actor_run_script(0x48,0x6061964);
  x022_actor_run_script(0x3f,0x6061964);
  x022_actor_run_script(0x41,0x6061964);
  x022_actor_run_script(0x42,0x6061964);
  x022_actor_run_script(0x44,0x6061964);
  x022_actor_run_script(0x3e,0x6061964);
  x022_actor_run_script(0x40,0x6061964);
  x022_actor_run_script(0x48,0x6061964);
  x022_actor_run_script(0x43,0x6061964);
  iVar3 = 0;
  s1st_sound_cmd(0xfb);
  do {
    f_0605EF74(*(undefined4 *)((int)pdVar4 + 0x24));
    iVar3 = iVar3 + 1;
    pdVar4 = (dword *)((int)pdVar4 + 4);
  } while (iVar3 < 3);
  (*(volatile u16 *)0x06064654) = (*(volatile u16 *)0x06064654) + 100;
  x022_wait(0x14);
  x022_actor_vanish_fx(0x46);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  s1st_sound_cmd(0x11);
  x022_camera_set_speed(0x40000,0x20000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1000;
  *pwVar1 = 0xec00;
  pwVar1[1] = 0x2e7;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x4100000,-1,0x5780000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_actor_boing(0x48,1);
  x022_actor_wait_script(0x48);
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x48,0x47);
  x022_wait(0x14);
  x022_actor_turn_to(0x48,-0x8000);
  x022_actor_turn_to(0x47,-0x8000);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x240000,0x120000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  pwVar1[1] = 0x73af;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x50);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_set_anim(0x14,4);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x3d);
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0xf);
  x022_say(0x3d,0x80);
  x002_prefetch_exit(3);
  x022_wait(10);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x20,0);
  x022_wait(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605ECCC ((s32 (*)())FN(0x0605ECCC))
#define f_0605ED00 ((s32 (*)())FN(0x0605ED00))
#undef f_0605ED34
int f_0605ED34(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int param_6);

ORIG(0x0605ED34) int f_0605ED34(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int param_6)
{
  /* funcdiff: --args 0x60E0000,0x60E0100,0x60E0200,5,4,0x10000;0x60E0000,0x60E0100,0x60E0200,2,2,-0x2000;0x60E0000,0x60E0100,0x60E0200,7,3,0x4000 */  /* three vector pointers into scratch RAM and small segment counts: the grid's junk counts (0x60b4400 segments) loop to the step limit in both versions and end apart, a loop that never returns */
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar11;
  int iVar12;
  int iVar13;
  
  piVar11 = (int *)0x0;
  if ((1 < param_4) && ((int)(uint)(1 < param_4) < param_5)) {
    (*(volatile u32 *)0x06064678) = param_4 + param_5;
    (*(volatile s32 *)0x060629D8) = (*(volatile s32 *)0x060629D8) + 1;
    if (200 < (*(volatile s32 *)0x060629D8)) {
      (*(volatile s32 *)0x060629D8) = 0;
    }
    iVar7 = *param_2;
    iVar3 = *param_1;
    iVar8 = param_2[1];
    iVar4 = param_1[1];
    iVar9 = param_2[2];
    iVar5 = param_1[2];
    iVar12 = 0;
    if (0 < param_4 + 1) {
      piVar2 = piVar11;
      do {
        piVar11 = (int *)f_0605ECCC();
        iVar6 = iVar12 * 0x100 + param_4 * -0x80;
        iVar6 = s1st___sdivsi3((iVar6 * iVar6 + param_4 * param_4 * -0x4000) * param_6 * 4, param_4 * param_4);
        piVar11[3] = iVar6;
        iVar6 = s1st___sdivsi3((iVar7 - iVar3) * iVar12, param_4);
        *piVar11 = *param_1 + iVar6;
        iVar6 = s1st___sdivsi3((iVar8 - iVar4) * iVar12, param_4);
        piVar11[1] = param_1[1] + iVar6 + piVar11[3];
        iVar6 = s1st___sdivsi3((iVar9 - iVar5) * iVar12, param_4);
        piVar11[2] = param_1[2] + iVar6;
        piVar11[4] = 0x40000;
        if ((iVar12 == 0) || (iVar12 == param_4)) {
          piVar11[10] = -10;
        }
        else {
          piVar11[10] = iVar12;
        }
        if (((piVar2 != (int *)0x0) && (piVar11 != (int *)0x0)) &&
           (puVar1 = (undefined4 *)f_0605ED00(), puVar1 != (undefined4 *)0x0)) {
          *puVar1 = piVar2;
          puVar1[1] = piVar11;
          puVar1[3] = (*(volatile s32 *)0x060629D8);
          puVar1[2] = 6000;
        }
        iVar12 = iVar12 + 1;
        piVar2 = piVar11;
      } while (iVar12 < param_4 + 1);
    }
    iVar4 = *param_2;
    iVar8 = *param_3;
    iVar9 = param_3[1];
    iVar5 = param_2[1];
    iVar12 = param_3[2];
    iVar7 = param_2[2];
    iVar6 = 0;
    iVar3 = (*(volatile s32 *)0x060629D8);
    if (0 < param_5 + 1) {
      iVar13 = 0;
      do {
        piVar2 = (int *)f_0605ECCC();
        iVar3 = iVar13 + param_5 * -0x80;
        iVar3 = s1st___sdivsi3((iVar3 * iVar3 + param_5 * param_5 * -0x4000) * param_6 * 4, param_5 * param_5);
        piVar2[3] = iVar3;
        iVar3 = s1st___sdivsi3((iVar8 - iVar4) * iVar6, param_5);
        *piVar2 = *param_2 + iVar3;
        iVar3 = s1st___sdivsi3((iVar9 - iVar5) * iVar6, param_5);
        piVar2[1] = param_2[1] + iVar3 + piVar2[3];
        iVar3 = s1st___sdivsi3((iVar12 - iVar7) * iVar6, param_5);
        piVar2[2] = param_2[2] + iVar3;
        piVar2[4] = 0x40000;
        if ((iVar6 == 0) || (iVar6 == param_5)) {
          iVar3 = -10;
        }
        else {
          iVar3 = iVar6 + param_4;
        }
        piVar2[10] = iVar3;
        if (((piVar11 != (int *)0x0) && (piVar2 != (int *)0x0)) &&
           (puVar1 = (undefined4 *)f_0605ED00(), puVar1 != (undefined4 *)0x0)) {
          *puVar1 = piVar11;
          puVar1[1] = piVar2;
          puVar1[3] = (*(volatile s32 *)0x060629D8);
          puVar1[2] = 6000;
        }
        iVar13 = iVar13 + 0x100;
        iVar6 = iVar6 + 1;
        iVar3 = (*(volatile s32 *)0x060629D8);
        piVar11 = piVar2;
      } while (iVar6 < param_5 + 1);
    }
  }
  else {
    iVar3 = 0;
  }
  return iVar3;
}

