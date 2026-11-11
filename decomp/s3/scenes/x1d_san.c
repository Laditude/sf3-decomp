/* X1D_SAN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#define f_0605F0B4 sc_d_san_0605F0B4   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605F32C sc_d_san_0605F32C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())FN1ST(0x06009B54))
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define s1st_sprite ((s32 (*)())FN1ST(0x06015740))
#define x006_4851C ((s32 (*)())0x06043E8C)
#define x006_gouraud_build ((s32 (*)())0x06043D84)
#define x006_gouraud_set ((s32 (*)())0x06043E20)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_map_get_block ((s32 (*)())0x06043D90)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x006_stream_busy ((s32 (*)())0x06043DA8)
#define f_0605E260 ((s32 (*)())FN(0x0605E260))
#define f_0605ED8C ((s32 (*)())FN(0x0605ED8C))
#define f_0606018C ((s32 (*)())FN(0x0606018C))
#define f_060601E8 ((s32 (*)())FN(0x060601E8))
#define f_06060224 ((s32 (*)())FN(0x06060224))
#define f_06060354 ((s32 (*)())FN(0x06060354))
#define f_06061654 ((s32 (*)())FN(0x06061654))
undefined4 f_0605E06C(void);
void f_0605E2D0(void);
void f_0605E3DC(void);
void f_0605E9FC(void);
void f_0605EA6C(int *param_1,int param_2);
void f_0605F0B4(void);
void f_0605F1BC(void);
void f_0605F32C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  x006_invalidate_stream();
  x006_rebuild_blocks();
  iVar2 = x002_flag_test(0x3d2);
  if (iVar2 == 0) {
    iVar4 = 0;
    iVar3 = x006_light_get();
    iVar2 = iVar3;
    do {
      uVar1 = *(undefined2 *)(iVar4 * 2 + 0x6061ff8);
      *(undefined2 *)(iVar2 + 0x26) = uVar1;
      x006_gouraud_set((int)(short)iVar4,(int)uVar1);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + 2;
    } while (iVar4 < 0x20);
    *(undefined2 *)(iVar3 + 0x20) = (*(volatile u16 *)0x06062038);
    *(undefined2 *)(iVar3 + 0x22) = (*(volatile u16 *)0x0606203A);
    f_0605E260(0xfffffff8,0xfffffffa,0xfffffff0);
    x002_flag_set(0x111);
    s1st_wait_frames(1);
    x002_flag_clear(0x111);
  }
  else {
    x002_cutscene_begin();
    x022_cutscene_start(0x6062110);
    x002_cutscene_end();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_06061654();
  }
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    f_0605E3DC();
  }
  (*(volatile u8 *)0x060B8799) = 0x21;
  (*(volatile u8 *)0x060B88A1) = 0x25;
  (*(volatile u8 *)0x060B8524) = 0x31;
  (*(volatile u8 *)0x060B8AE2) = 0x12;
  (*(volatile u8 *)0x060B8AE3) = 0x12;
  (*(volatile u8 *)0x060B8AE4) = 0x12;
  (*(volatile u8 *)0x060B8AE5) = 0x12;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E2D0) void f_0605E2D0(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_say(-1,0x80);
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x40;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x28;
  x002_flag_set(0xc11);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  f_06060354(0xb0,0x3c00000,0x4500000);
  iVar2 = f_0606018C(0xb0);
  (*(short * *)((u8 *)pipe_frame + 0xC)) = (short *)(iVar2 + 10);
  *(*(short * *)((u8 *)pipe_frame + 0xC)) = *(*(short * *)((u8 *)pipe_frame + 0xC)) - 0x900;
  iVar2 = f_0606018C(0xb0);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) + 0x180000;
  x022_actor_set_pos(7,0x3d80000,0x3500000);
  x022_camera_move(0x4500000,-1,0x2900000,0);
  x022_load_char_sprites(0x60621f4,0x267000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x3c);
  x005_obj_wait_move((*(volatile u32 *)0x060636D0));
  s1st_load_wait();
  x022_actors_add(0x6062194);
  f_0605E9FC();
  x022_actor_turn_to(7,0x4000);
  (*(volatile u32 *)0x06023B04) = 0x979;
  x005_obj_set_script((*(volatile u32 *)0x060636D0),0x6061f58);
  s1st_fade_wait();
  x022_actor_turn_toward(0x28,0x40);
  x022_portrait_preload(0x28);
  x022_portrait_preload(0x40);
  x022_portrait_preload(0x20);
  x022_wait(0x28);
  x022_say(0x28,0x80);
  x022_camera_follow(7,1);
  x022_camera_yaw_to(0x14a0000,0x78);
  x022_wait(10);
  x005_obj_wait_move((*(volatile u32 *)0x060636D0));
  x005_obj_set_script((*(volatile u32 *)0x060636D0),0x6061f58);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x40,0x28);
  x005_obj_wait_move((*(volatile u32 *)0x060636D0));
  x005_obj_set_script((*(volatile u32 *)0x060636D0),0x6061f58);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_say(0x40,0x80);
  x022_actor_wait_anim_id(0x40,3);
  x005_obj_wait_move((*(volatile u32 *)0x060636D0));
  x005_obj_set_script((*(volatile u32 *)0x060636D0),0x6061f58);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x40);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x005_obj_wait_move((*(volatile u32 *)0x060636D0));
  x005_obj_set_script((*(volatile u32 *)0x060636D0),0x6061f58);
  x022_wait(10);
  x005_obj_wait_move((*(volatile u32 *)0x060636D0));
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  x022_actor_walk_to(0x3f,0x3d00000,0x4500000);
  x022_actor_walk_to(0x3e,0x3d00000,0x4300000);
  x022_actor_wait_move(0x3e);
  f_060601E8(0xb0,0x20000,0x10000);
  x022_actor_set_speed(0x3e,0x40000,0x20000);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_turn_to(0x3e,0);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_walk_to(0x3f,0x4000000,0x4580000);
  f_06060224(0xb0,0x6061f98);
  x022_actor_walk_to(0x3e,0x4000000,0x4400000);
  x022_actor_wait_move(0x3e);
  x022_wait(0x1e);
  x022_actor_hop(0x3f,1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3f00000,0x4700000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3f00000,0x4500000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4300000,0x4500000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_hop(0x3e,2);
  x022_wait(10);
  x022_actor_hop(0x3e,2);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3f00000,0x4300000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,0);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_camera_follow(0x40,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3b00000,0x3100000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_camera_wait();
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_say(0x40,0x80);
  x022_camera_move(0x3b00000,-1,0x2b00000,1);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x20,0x3d);
  x022_actor_turn_toward(0x28,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_wait(0x14);
  x022_camera_follow(7,1);
  x022_camera_wait();
  x022_actor_turn_toward(0x40,7);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(7,0x40);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_toward(0x20,7);
  x022_actor_turn_toward(0x28,7);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  f_0605EA6C(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),3);
  x002_flag_clear(0x12f);
  iVar2 = x022_actor_get(7);
  *(undefined4 *)(iVar2 + 0x54) = 0;
  iVar2 = f_0606018C(0xb0);
  *(undefined4 *)(iVar2 + 0x54) = 0;
  return;
}

ORIG(0x0605E9FC) void f_0605E9FC(void)
{
  int iVar1;
  
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x3d);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  iVar1 = x022_actor_get(7);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  iVar1 = x022_actor_get(0x40);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  iVar1 = x022_actor_get(0x28);
  *(dword *)(iVar1 + 0x54) = 0x60636a0;
  return;
}

ORIG(0x0605EA6C) void f_0605EA6C(int *param_1,int param_2)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = x022_actor_get(7);
  (*(volatile u32 *)0x06062204) = *(undefined4 *)(iVar1 + 0xc);
  (*(volatile u32 *)0x06062208) = *(undefined4 *)(iVar1 + 0x10);
  iVar3 = 0;
  (*(volatile u32 *)0x0606220C) = *(undefined4 *)(iVar1 + 0x14);
  piVar2 = param_1;
  if (0 < param_2) {
    do {
      x022_actor_set_speed(*piVar2,0x60000,0x30000);
      x022_actor_run_script(*piVar2,0x6062200);
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 < param_2);
  }
  x022_actor_wait_script(param_1[iVar3 + -1]);
  return;
}


ORIG(0x0605F1BC) void f_0605F1BC(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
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
      if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile u16 *)0x06063710) << 0x10) {
        a0 = 0x60636a0;
      }
      else {
        a0 = 0x60636e0;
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
        iVar2 = x006_map_get_block((int)(short)(iVar3 >> 5),(int)(short)(iVar2 >> 5));
        if (iVar2 == 0) goto LAB_0605f2ca;
        *(undefined2 *)(dVar5 + 8) = *(undefined2 *)(iVar2 + 8);
        *(undefined2 *)(dVar5 + 4) = *(undefined2 *)(iVar2 + 4);
        *(undefined2 *)(dVar5 + 2) = *(undefined2 *)(iVar2 + 2);
      }
      if ((-1 < iVar1) && (*(short *)(dVar5 + 2) != 0xff)) {
        f_0605ED8C(&(*(int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_sprite(a0_00);
      }
    }
LAB_0605f2ca:
    a0_00 = a0_00 + 0x14;
    dVar5 = dVar5 + 0xc;
    iVar6 = iVar6 + 1;
    psVar4 = psVar4 + 4;
    if (0x95 < iVar6) {
      return;
    }
  } while( true );
}


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0606029C ((s32 (*)())FN(0x0606029C))
int f_0605E324(void);

ORIG(0x0605E324) int f_0605E324(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x14);
  f_06060224(0x2a,0x6062f90);
  f_0606029C(0x2a);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3500000,0x3d00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x022_wait(0x14);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605FDF8 ((s32 (*)())FN(0x0605FDF8))
#define f_0605FE78 ((s32 (*)())FN(0x0605FE78))
#define f_060603BC ((s32 (*)())FN(0x060603BC))
#define f_060604B8 ((s32 (*)())FN(0x060604B8))
#define f_06060A58 ((s32 (*)())FN(0x06060A58))
void f_0605EB20(void);

ORIG(0x0605EB20) void f_0605EB20(void)
{
  u8 *p;
  u8 *o;
  u16 *t;
  s32 x, z;

  p = (u8 *)MEM32(MEM32(0x00290000));
  MEM32(0x060634C8) = (u32)p;
  if ((MEM8(p) & 2) && !(MEM8(p) & 0x80)) {
    MEM32(0x060634C4) = 0x060A000C;
    MEM16(0x060634C0) = MEM16(0x060A0008);
  } else {
    MEM32(0x060634C4) = 0x0029210C;
    MEM16(0x060634C0) = MEM16(0x00292108);
  }
  f_0605FDF8();
  f_0605FE78(0x06062300);
  f_060604B8((s8)MEMS16(MEM32(MEM32(0x060634C8) + 12) + 12));
  f_06060A58();
  f_060603BC(0x189, 0xC0000);
  x006_set_hooks(0x0606233C);
  o = (u8 *)x005_obj_alloc();
  MEM32(0x060636D0) = (u32)o;
  if (o == 0) {
    s1st_debug_print(0x0605EB08, 0x18, 0x18);
  } else {
    MEM32(o + 88) = 0;
    MEM8(o + 92) = 0;
    o = (u8 *)MEM32(0x060636D0);
    MEM32(o + 12) = 0;
    MEM32(o + 16) = 0;
    MEM32(o + 20) = 0;
    MEM32(o + 60) = 0x80000000;
    MEM32(o + 64) = 0x80000000;
    MEM32(o + 60) = 0x80000000;
    MEM32(o + 40) = 0;
    MEM32(o + 44) = 0;
    MEM32(o + 48) = 0;
    MEM32(o + 28) = 0x10000;
    MEM32(o + 32) = 0x10000;
    MEM32(o + 36) = 0x10000;
    if (MEMS16(MEM32(0x0602A054) + 0x12) == 4 && x002_flag_test(0xC11) == 0)
      x005_obj_set_script(MEM32(0x060636D0), 0x0606229C);
  }
  MEM16(0x06063710) = 0x43C;
  for (z = 4; z <= 59; z++) {
    for (x = 4; x <= 59; x++) {
      t = (u16 *)(0x060B6000 + (0x100 + (z - 4) * 0x40 + x) * 2);
      *t = (*t & 0xFF00) | 2;
    }
  }
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EDF4(void);

ORIG(0x0605EDF4) void f_0605EDF4(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  dword a0;
  int *piVar5;
  ushort *puVar6;
  int *piVar7;
  short *psVar8;
  
  if ((*(*(u8 *volatile *)0x060634C8) & 2) == 0) {
    f_0605F32C();
  }
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(u8 *volatile *)0x060634C8) + 0x10) * 0x20000;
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
  s1st_09ADC((int)*(short *)((*(u8 *volatile *)0x060634C8) + 0x30));
  piVar5 = (*(volatile u32 *)0x060634C4);
  if ((*(volatile u32 *)0x060634C4) < 0x6000000) {
    piVar5 = (int *)((uint)(*(volatile u32 *)0x060634C4) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile u16 *)0x06063720) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile u16 *)0x06063764) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile u16 *)0x06063728) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile u16 *)0x0606372A) * -0x10000;
  iVar1 = (int)(*(volatile u16 *)0x060634C0);
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x34)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (ushort *)((int)piVar5 + 0x3a);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x38)) = (undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x3C)) = piVar5 + 10;
    (*(undefined2 * *)((u8 *)pipe_frame + 0x40)) = (undefined2 *)((int)piVar5 + 0x26);
    psVar8 = (short *)((int)piVar5 + 0x22);
    piVar7 = piVar5 + 9;
    (*(int * *)((u8 *)pipe_frame + 0x44)) = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)(*(int * *)((u8 *)pipe_frame + 0x44)) << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar8 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar7 << 0x10;
      if ((0 < *piVar5) &&
         (((*(volatile u8 *)0x06063768) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x40));
        *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x3C));
        (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x38));
        if ((*(volatile u16 *)0x06063710) * -0x10000 < (*(int *)((u8 *)pipe_frame + 0x0))) {
          a0 = 0x60636a0;
        }
        else {
          a0 = 0x60636e0;
        }
        s1st_CC60(a0);
        s1st_09ADC((int)*(short *)((*(u8 *volatile *)0x060634C8) + 0x30));
        iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(*(short * *)((u8 *)pipe_frame + 0x34)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          f_0605ED8C(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = iVar2 >> 23;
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
      psVar8 = psVar8 + 0x1e;
      piVar7 = piVar7 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x38)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x38)) + 0x1e;
      (*(int * *)((u8 *)pipe_frame + 0x3C)) = (*(int * *)((u8 *)pipe_frame + 0x3C)) + 0xf;
      piVar5 = piVar5 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x40)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x40)) + 0x1e;
      (*(int * *)((u8 *)pipe_frame + 0x44)) = (*(int * *)((u8 *)pipe_frame + 0x44)) + 0xf;
    } while (iVar1 != 0);
  }
  s1st_15650();
  return;
}

