/* X1FED68.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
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
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define f_0605F934 ((s32 (*)())FN(0x0605F934))
#define f_0605F990 ((s32 (*)())FN(0x0605F990))
#define f_0605F9CC ((s32 (*)())FN(0x0605F9CC))
#define f_0605FA7C ((s32 (*)())FN(0x0605FA7C))
#define f_0605FAFC ((s32 (*)())FN(0x0605FAFC))
void f_0605E094(void);
void f_0605E7C4(void);
void f_0605E8DC(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) void f_0605E9C8(void);

ORIG(0x0605E094) void f_0605E094(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  f_0605E7C4();
  (*(volatile u32 *)0x06023B04) = 0x9b4;
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x1d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_turn_to(0x1d,0x7000);
  x022_actor_turn_to(0x15,0x7000);
  x022_actor_turn_to(0x3d,0x7000);
  f_0605FAFC(0x3c,0x3800000,0x4000000);
  f_0605FAFC(0x3d,0x3800000,0x4000000);
  iVar2 = f_0605F934(0x3c);
  *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0xd556;
  iVar2 = f_0605F934(0x3d);
  *(short *)(iVar2 + 8) = *(short *)(iVar2 + 8) + 0xd556;
  f_0605F9CC(0x3c,0x6060d10);
  f_0605F9CC(0x3d,0x6060d78);
  x022_actor_set_pos(0x14,0x2b00000,0x6300000);
  x022_actor_turn_to(0x14,0x7000);
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2b00000,0x5900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x1d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0x2d00000,0x5b00000);
  x022_actor_walk_to(0x1d,0x2b00000,0x5d00000);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2900000,0x5b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_turn_to(0x1d,0x7000);
  x022_wait(10);
  x022_actor_turn_to(0x1d,0x7000);
  x022_actor_turn_to(0x15,0x7000);
  x022_actor_turn_to(0x3d,0x7000);
  x022_actor_turn_to(0x14,0x7000);
  x022_wait(0x28);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x71c;
  puVar1[1] = 0xe000;
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x2e30000,-1,0x5050000,1);
  x022_camera_wait();
  x022_wait(0x46);
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x1d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x28);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_turn_to(0x1d,0x4000);
  x022_actor_turn_to(0x15,0x4000);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x1d,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x4c50000,-1,0x5500000,1);
  x022_actor_set_speed(0x3e,0x20000,0x10000);
  x022_actor_set_speed(0x3f,0x20000,0x10000);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_set_speed(0x41,0x20000,0x10000);
  f_0605F990(0x3c,0x20000,0x10000);
  f_0605F990(0x3d,0x20000,0x10000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4f00000,0x5b00000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x5100000,0x5900000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4d00000,0x5900000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4f00000,0x5700000);
  f_0605FA7C(0x3c,0x4a00000,0x5200000);
  f_0605FA7C(0x3d,0x4a00000,0x5200000);
  x022_wait(0x3c);
  x022_camera_wait();
  x022_wait(0x78);
  x022_camera_follow(0x14,1);
  x022_wait(100);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x14,0x1d);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1d,0x3d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_wait(0x14);
  x022_say(0x1d,0x80);
  x022_wait(0x14);
  x022_camera_follow(0x1d,1);
  x022_camera_set_speed(0x40000,0x20000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_move(0x2ee0000,-1,0x4d00000,1);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x3b00000,0x5100000);
  x022_camera_wait();
  x022_actor_turn_toward(0x15,0x1d);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_wait(0x50);
  x022_actor_turn_toward(0x15,0x1d);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_actor_turn_toward(0x1d,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x1d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x14);
  x022_actor_walk_to(0x15,0x2b00000,0x5900000);
  x022_actor_walk_to(0x3d,0x2b00000,0x5900000);
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x1d);
  x022_wait(10);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x4500000,0x5100000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4f00000,0x5900000);
  x022_wait(0xa0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E7C4) void f_0605E7C4(void)
{
  s1st_decompress(0x6061ce8,0x294fe0);
  (*(volatile u32 *)0x06062670) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062660) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062670),0x18,0x18,1,0x294fe0,0);
  (*(volatile u32 *)0x06062674) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062664) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062674),0x18,0x18,1,0x295d60,0);
  (*(volatile u32 *)0x06062678) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062668) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062678),0x18,0x18,1,0x296f60,0);
  (*(volatile u16 *)0x06060F3A) = (undefined2)(*(volatile u32 *)0x06062670);
  (*(volatile u16 *)0x06060F46) = (undefined2)(*(volatile u32 *)0x06062674);
  (*(volatile u16 *)0x06060F52) = (undefined2)(*(volatile u32 *)0x06062678);
  (*(volatile u8 *)0x0606267C) = 0;
  (*(volatile u8 *)0x0606267D) = 1;
  (*(volatile u8 *)0x0606267E) = 2;
  s1st_task_add(FN(0x0605E8DC),0x100);
  s1st_task_add(FN(0x0605E9C8),0x100);
  return;
}

ORIG(0x0605E8DC) void f_0605E8DC(void)
{
  int a4;
  int a4_00;
  
  (*(volatile u8 *)0x06061088) = (*(volatile u8 *)0x06061088) + '\x01';
  if ((*(volatile u8 *)0x06061088) == '\x04') {
    (*(volatile u8 *)0x06061088) = '\0';
    (*(volatile u8 *)0x0606267C) = (*(volatile u8 *)0x0606267C) + 1;
    (*(volatile u8 *)0x0606267D) = (*(volatile u8 *)0x0606267D) + 1;
    (*(volatile u8 *)0x0606267E) = (*(volatile u8 *)0x0606267E) + 1;
    if (8 < (*(volatile u8 *)0x0606267C)) {
      (*(volatile u8 *)0x0606267C) = 2;
    }
    if (8 < (*(volatile u8 *)0x0606267D)) {
      (*(volatile u8 *)0x0606267D) = 2;
    }
    if (8 < (*(volatile u8 *)0x0606267E)) {
      (*(volatile u8 *)0x0606267E) = 2;
    }
  }
  a4 = (uint)(*(volatile u8 *)0x0606267D) * 0x480 + 0x294fe0;
  a4_00 = (uint)(*(volatile u8 *)0x0606267E) * 0x480 + 0x294fe0;
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062670),0x18,0x18,1,(uint)(*(volatile u8 *)0x0606267C) * 0x480 + 0x294fe0,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062674),0x18,0x18,1,a4,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)0x06062678),0x18,0x18,1,a4_00,0);
  return;
}

ORIG(0x0605E9C8) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) void f_0605E9C8(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = f_0605F934(0x3c);
  (*(volatile u32 *)0x060625B4) = *(int *)(iVar2 + 0xc);
  iVar2 = f_0605F934(0x3c);
  (*(volatile u32 *)0x060625B8) = *(int *)(iVar2 + 0x10);
  iVar2 = f_0605F934(0x3c);
  (*(volatile u32 *)0x060625BC) = *(int *)(iVar2 + 0x14);
  (*(volatile s16 *)0x060625B0) = 0;
  (*(volatile s16 *)0x060625AC) = 0;
  iVar2 = f_0605F934(0x3c);
  (*(volatile s16 *)0x060625AE) = *(short *)(iVar2 + 8);
  (*(volatile u32 *)0x060625CC) = 0x10000;
  (*(volatile u32 *)0x060625C8) = 0x10000;
  (*(volatile u32 *)0x060625C4) = 0x10000;
  if ((*(volatile s8 *)0x06061090) == '\0') {
    (*(volatile s32 *)0x0606108C) = (*(volatile s32 *)0x0606108C) + 0x51e;
    if (0x6666 < (*(volatile s32 *)0x0606108C)) {
      (*(volatile s8 *)0x06061090) = '\x01';
    }
  }
  else {
    (*(volatile s32 *)0x0606108C) = (*(volatile s32 *)0x0606108C) + -0x51e;
    if ((*(volatile s32 *)0x0606108C) < 0) {
      (*(volatile s8 *)0x06061090) = '\0';
    }
  }
  s1st_15620();
  s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x060625B4),(*(volatile u32 *)0x060625B8),(*(volatile u32 *)0x060625BC));
  s1st_09A64((int)(*(volatile s16 *)0x060625AC));
  s1st_09ADC((int)(*(volatile s16 *)0x060625AE));
  s1st_09B54((int)(*(volatile s16 *)0x060625B0));
  s1st_slScale((*(volatile u32 *)0x060625C4),(*(volatile u32 *)0x060625C8),(*(volatile u32 *)0x060625CC));
  iVar2 = 0;
  do {
    s1st_15620();
    iVar1 = (int)(short)iVar2;
    s1st_slTranslate(*(int *)(iVar1 * 0xc + 0x6060f98),(&(*(volatile u32 *)0x06060F9C))[iVar1 * 3],
                     (&(*(volatile u32 *)0x06060FA0))[iVar1 * 3]);
    s1st_slScale(*(int *)(iVar2 * 8 + 0x6061028),(&(*(volatile u32 *)0x0606102C))[iVar2 * 2],0x10000);
    if ((((iVar2 == 0) || (iVar2 == 4)) || (iVar2 == 7)) || (iVar2 == 2)) {
      s1st_170DC(0x6060f5c);
    }
    if (((iVar2 == 3) || (iVar2 == 6)) || ((iVar2 == 9 || (iVar2 == 0xb)))) {
      s1st_170DC(0x6060f70);
    }
    if (((iVar2 == 1) || (iVar2 == 5)) || ((iVar2 == 8 || (iVar2 == 10)))) {
      s1st_170DC(0x6060f84);
    }
    s1st_15650();
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0xc);
  s1st_15650();
  return;
}

