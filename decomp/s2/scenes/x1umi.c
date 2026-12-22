/* X1UMI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605F69C ((s32 (*)())FN(0x0605F69C))
#define f_0605F71C ((s32 (*)())FN(0x0605F71C))
#define f_0605FA30 ((s32 (*)())FN(0x0605FA30))
#define f_0605FA8C ((s32 (*)())FN(0x0605FA8C))
#define f_0605FAC8 ((s32 (*)())FN(0x0605FAC8))
#define f_0605FC64 ((s32 (*)())FN(0x0605FC64))
#define f_0605FCD0 ((s32 (*)())FN(0x0605FCD0))
#define f_0606025C ((s32 (*)())FN(0x0606025C))
#define f_060606B0 ((s32 (*)())FN(0x060606B0))
undefined4 f_0605E078(void);
void f_0605E70C(void);
void f_0605E7D8(void);
void f_0605E81C(void);
void f_0605E868(void);
uint f_0605E8B4(void);
void f_0605EAFC(void);
void f_0605EB84(void);

ORIG(0x0605E078) undefined4 f_0605E078(void)
{
  word *pwVar1;
  int iVar2;
  uint uVar3;
  code *pcVar4;
  int iVar5;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    (*(volatile u32 *)0x06062800) = f_0605FA30(5);
    (*(volatile u32 *)0x06062820) = f_0605FA30(0);
    (*(volatile u32 *)0x06062824) = f_0605FA30(1);
    (*(volatile u32 *)0x06062828) = f_0605FA30(2);
    (*(volatile u32 *)0x0606282C) = f_0605FA30(8);
    (*(volatile u32 *)0x06062830) = f_0605FA30(9);
    iVar2 = f_0605FA30(1);
    *(word *)(iVar2 + 8) = 0xe000;
    iVar2 = f_0605FA30(2);
    *(word *)(iVar2 + 8) = 0x6200;
    s1st_task_add(FN(0x0605E81C),0x100);
    s1st_task_add(FN(0x0605E868),0x100);
    s1st_task_add(FN(0x0605E8B4),0x100);
    pcVar4 = (code *)FN(0x06061204);
  }
  else {
    x002_cutscene_begin();
    x022_load_char_sprites(0x6061638,0x278000);
    s1st_load_wait();
    x022_cutscene_start(0x6061608);
    (*(volatile u32 *)0x06062800) = f_0605FA30(5);
    (*(volatile u32 *)0x06062820) = f_0605FA30(0);
    (*(volatile u32 *)0x06062824) = f_0605FA30(1);
    (*(volatile u32 *)0x06062828) = f_0605FA30(2);
    (*(volatile u32 *)0x0606282C) = f_0605FA30(8);
    (*(volatile u32 *)0x06062830) = f_0605FA30(9);
    *(word *)((*(volatile u32 *)0x06062824) + 8) = 0xe000;
    *(word *)((*(volatile u32 *)0x06062828) + 8) = 0x6200;
    iVar2 = x022_actor_get(0x14);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = x022_actor_get(0x1b);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(0x1b);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    iVar2 = x022_camera_obj();
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    *(*(s16 *volatile *)0x0603CA80) = 0xfc5a;
    pwVar1[1] = 0xb000;
    *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    *(dword *)(pwVar1 + 2) = 0xfd440000;
    *(*(u32 *volatile *)0x0603CA2C) = 0xfd440000;
    x022_camera_move(0x1440000,-1,0xd90000,0);
    s1st_task_add(FN(0x0605E81C),0x100);
    s1st_task_add(FN(0x0605E868),0x100);
    s1st_task_add(FN(0x0605E8B4),0x100);
    x022_wait(3);
    s1st_sound_cmd(0x27a);
    x022_wait(3);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_camera_yaw_to(0x900000,0x5a);
    x022_wait(0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9b3;
    iVar2 = x002_promotion_tier(0x1b);
    iVar5 = 0x57;
    if (iVar2 == 0) {
      iVar5 = 0x1b;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(0x1e);
    s1st_task_add(FN(0x0605E6E4),0x100);
    x022_actor_set_speed(0x1b,0x30000,0x10000);
    iVar2 = x022_actor_get(0x1b);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    x022_actor_set_anim(0x1b,2);
    x022_actor_run_script(0x1b,0x6061640);
    x022_actor_wait_script(0x1b);
    iVar2 = x022_actor_get(0x1b);
    x005_obj_move_to(iVar2,0x1350000,0xffb00000,0x1230000);
    x022_actor_wait_move(0x1b);
    x022_actor_run_script(0x1b,0x606170c);
    x022_wait(0x3c);
    iVar2 = x002_promotion_tier(0x16);
    iVar5 = 0x52;
    if (iVar2 == 0) {
      iVar5 = 0x16;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(0x3c);
    x022_actor_run_script(0x1b,0x6061900);
    iVar2 = x022_actor_get(0x1b);
    x005_obj_move_to(iVar2,0xff1a0000,0xffc40000,0x1200000);
    x022_actor_set_speed(0x1b,0x100000,0x10000);
    x022_wait(0x5a);
    s1st_task_remove(FN(0x0605E6E4));
    x022_say_face(-1,0x80,0x9d);
    x022_wait(0x14);
    iVar2 = x002_promotion_tier(7);
    iVar5 = 0x5b;
    if (iVar2 == 0) {
      iVar5 = 7;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(10);
    iVar2 = x002_promotion_tier(0x14);
    iVar5 = 0x50;
    if (iVar2 == 0) {
      iVar5 = 0x14;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(10);
    x022_say_face(-1,0x80,0x1f);
    x022_wait(0x32);
    x022_say_face(-1,0x80,0x5c);
    x022_wait(10);
    s1st_sound_cmd(0x271);
    x022_wait(0x5a);
    (*(volatile u32 *)0x06062810) = *(undefined4 *)((*(volatile u32 *)0x06062800) + 0xc);
    (*(volatile u32 *)0x06062814) = *(undefined4 *)((*(volatile u32 *)0x06062800) + 0x14);
    (*(volatile u32 *)0x060627F8) = 0;
    (*(volatile u32 *)0x060627FC) = 0;
    (*(volatile u8 *)0x06062834) = 0;
    s1st_task_add(FN(0x0605E70C),0x100);
    x022_wait(300);
    iVar2 = x002_promotion_tier(0x15);
    iVar5 = 0x51;
    if (iVar2 == 0) {
      iVar5 = 0x15;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(0x1e);
    iVar2 = x002_promotion_tier(0x17);
    iVar5 = 0x53;
    if (iVar2 == 0) {
      iVar5 = 0x17;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(10);
    iVar2 = x002_promotion_tier(0x16);
    iVar5 = 0x52;
    if (iVar2 == 0) {
      iVar5 = 0x16;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(0x1e);
    x022_say_face(-1,0x80,0xb4);
    iVar2 = x002_promotion_tier(0x14);
    iVar5 = 0x50;
    if (iVar2 == 0) {
      iVar5 = 0x14;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(5);
    iVar2 = x002_promotion_tier(0x15);
    iVar5 = 0x51;
    if (iVar2 == 0) {
      iVar5 = 0x15;
    }
    x022_say_face(-1,0x80,iVar5);
    x022_wait(0x28);
    s1st_task_add(FN(0x0605E7D8),0x100);
    f_0605FA8C(0,0x20000,0x10000);
    f_0605FAC8(0,0x6061808);
    x022_wait(0x78);
    s1st_sound_cmd(0xf0);
    (*(volatile u32 *)0x06023AF4) = 0xa0;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xa0);
    s1st_fade_wait();
    s1st_sound_cmd(0xfb);
    s1st_task_remove(FN(0x0605E70C));
    s1st_task_remove(FN(0x0605E7D8));
    uVar3 = x002_force_nibble_get(0x80);
    if ((uVar3 & 7) != 0) {
      x002_force_nibble_set(0x80,0);
    }
    uVar3 = x002_force_nibble_get(0x1c);
    if ((uVar3 & 7) != 0) {
      x002_force_nibble_set(0x1c,0);
    }
    uVar3 = x002_force_nibble_get(0x6c);
    if ((uVar3 & 7) != 0) {
      x002_force_nibble_set(0x6c,0);
    }
    s1st_task_remove(FN(0x0605EC78));
    s1st_task_remove(FN(0x0605ED54));
    s1st_DEC0(0x10000);
    x002_flag_set(0x113);
    x002_flag_set(0x10f);
    (*(volatile u32 *)0x06023AF4) = 0x1e;
    x022_fade_color(0,0,0);
    s1st_fade_wait();
    x003_msg_window(0x9c0,0xa0,100,0x101);
    x022_wait(0x1e);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S2 "Chapter 4 End" card or jingle;
     * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD: flag 0x119, the heal and the save offer) */
    if (bank_sync_on()) SYNC_OWN_END_CARD(); else f_0606025C(4,1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    pcVar4 = (code *)0x602a33c;
  }
  (*pcVar4)();
  return 0;
}

ORIG(0x0605E70C) void f_0605E70C(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = (*(volatile u32 *)0x06062800);
  if ((*(volatile u8 *)0x06062834) == '\0') {
    (*(volatile s32 *)0x060627F8) = (*(volatile s32 *)0x060627F8) + 0x400;
    if ((int)0xffff < (*(volatile s32 *)0x060627F8)) {
      (*(volatile u8 *)0x06062834) = '\x01';
    }
  }
  else if ((*(volatile u8 *)0x06062834) == '\x01') {
    (*(volatile s32 *)0x060627F8) = (*(volatile s32 *)0x060627F8) + 0x400;
    (*(volatile s32 *)0x060627FC) = (*(volatile s32 *)0x060627FC) + -0x400;
    if ((*(volatile s32 *)0x060627FC) < (int)0xffff4001) {
      (*(volatile u8 *)0x06062834) = '\x02';
    }
  }
  else if ((*(volatile u8 *)0x06062834) == '\x02') {
    (*(volatile s32 *)0x060627F8) = (*(volatile s32 *)0x060627F8) + -0x200;
  }
  *(int *)((*(volatile u32 *)0x06062800) + 0xc) = *(int *)((*(volatile u32 *)0x06062800) + 0xc) + (*(volatile s32 *)0x060627F8);
  *(int *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + (*(volatile s32 *)0x060627FC);
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar2 = s1st_slAtan(*(int *)(iVar1 + 0x14) - (*(volatile u32 *)0x06062814),*(int *)(iVar1 + 0xc) - (*(volatile u32 *)0x06062810));
  iVar1 = (*(volatile u32 *)0x06062800);
  *(short *)((*(volatile u32 *)0x06062800) + 8) = (short)iVar2;
  (*(volatile u32 *)0x06062810) = *(undefined4 *)(iVar1 + 0xc);
  (*(volatile u32 *)0x06062814) = *(undefined4 *)(iVar1 + 0x14);
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  short sVar1;
  
  sVar1 = (*(volatile s16 *)0x0606181C) + -0x36;
  (*(volatile s16 *)0x0606181C) = sVar1;
  *(short *)((*(volatile u32 *)0x06062824) + 8) = -sVar1;
  *(word *)((*(volatile u32 *)0x06062828) + 8) = -sVar1 + 0x8200;
  if (sVar1 == 0) {
    s1st_task_remove(FN(0x0605E7D8));
  }
  return;
}

ORIG(0x0605E81C) void f_0605E81C(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x0606181E));
  iVar2 = s1st_slMulFX(iVar1,0x20000);
  iVar1 = (*(volatile u32 *)0x06062800);
  *(int *)((*(volatile u32 *)0x06062800) + 0x10) = iVar2;
  *(undefined4 *)(iVar1 + 0x2c) = 0;
  (*(volatile s16 *)0x0606181E) = (*(volatile s16 *)0x0606181E) + 0x300;
  return;
}

ORIG(0x0605E868) void f_0605E868(void)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06061820));
  iVar1 = s1st_slMulFX(iVar1,0x20000);
  *(int *)((*(volatile u32 *)0x06062820) + 0x10) = iVar1;
  *(undefined4 *)((*(volatile u32 *)0x06062820) + 0x2c) = 0;
  (*(volatile s16 *)0x06061820) = (*(volatile s16 *)0x06061820) + 0x300;
  return;
}

ORIG(0x0605E8B4) uint f_0605E8B4(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int a0;
  uint uVar1;
  
  uVar1 = (*(volatile s32 *)0x06061824);
  if ((*(volatile s32 *)0x06061824) == 10) {
    s1st_15620();
    s1st_CC60(0x606296c);
    s1st_15620();
    s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    s1st_CC60(0x6062d10);
    s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    s1st_15650();
    s1st_15650();
    a0 = x005_obj_create(0x1188,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
    if (a0 != 0) {
      (*(int *)((u8 *)pipe_frame + 0xC)) = a0;
      x005_obj_set_anim(a0,1);
      x005_obj_set_script((*(int *)((u8 *)pipe_frame + 0xC)),0x6061828);
      *(undefined1 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x5d) = 0;
      *(undefined1 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x61) = 0;
      *(dword *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x70) = FN(0x0605EA50);
      *(undefined4 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x1c) = 0x4000;
      *(undefined4 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x20) = 0x4000;
      *(undefined4 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x24) = 0x4000;
      *(byte *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x62) = *(byte *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x62) | 2;
      *(byte *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x5c) = *(byte *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x5c) | 0x40;
      (*(volatile s32 *)0x06061824) = 0;
    }
    s1st_15620();
    s1st_CC60(0x60629a4);
    s1st_15620();
    s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    s1st_CC60(0x6062d10);
    s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    s1st_15650();
    s1st_15650();
    (*(int *)((u8 *)pipe_frame + 0xC)) = x005_obj_create(0x1188,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)));
    uVar1 = 0;
    if ((*(int *)((u8 *)pipe_frame + 0xC)) != 0) {
      x005_obj_set_anim((*(int *)((u8 *)pipe_frame + 0xC)),1);
      x005_obj_set_script((*(int *)((u8 *)pipe_frame + 0xC)),0x6061828);
      *(undefined1 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x5d) = 0;
      *(undefined1 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x61) = 0;
      *(dword *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x70) = FN(0x0605EA50);
      *(undefined4 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x1c) = 0x4000;
      *(undefined4 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x20) = 0x4000;
      *(undefined4 *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x24) = 0x4000;
      *(byte *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x62) = *(byte *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x62) | 2;
      uVar1 = (int)*(char *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x5c) | 0x40;
      *(char *)((*(int *)((u8 *)pipe_frame + 0xC)) + 0x5c) = (char)uVar1;
      (*(volatile s32 *)0x06061824) = 0;
    }
  }
  if ((int)(*(volatile s32 *)0x06061824) < 0xf) {
    (*(volatile s32 *)0x06061824) = (*(volatile s32 *)0x06061824) + 1;
  }
  return uVar1;
}

ORIG(0x0605EAFC) void f_0605EAFC(void)
{
  int iVar1;
  
  (*(volatile s16 *)0x060618D4) = (*(volatile s16 *)0x060618D4) + 1;
  x006_light_set_vector((*(volatile s32 *)0x060618DC),(*(short *)((*(volatile u32 *)0x06062CF4) + MAPHDR_S12(0x46)) + 6) * 0x10000,(*(volatile s32 *)0x060618DC));
  (*(volatile s32 *)0x060618D8) = (*(volatile s32 *)0x060618D8) + 0xccc;
  iVar1 = (*(volatile s32 *)0x060618DC) + 0x1999;
  if ((int)0x1ffffff < (*(volatile s32 *)0x060618DC) + 0x1999) {
    iVar1 = (*(volatile s32 *)0x060618DC) + 0x4001999;
  }
  (*(volatile s32 *)0x060618DC) = iVar1;
  if ((int)0x75300000 < (*(volatile s32 *)0x060618D8)) {
    (*(volatile s32 *)0x060618D8) = 0;
  }
  f_0605FCD0(0x10000);
  return;
}

ORIG(0x0605EB84) void f_0605EB84(void)
{
  undefined4 uVar1;
  
  (*(char *volatile *)0x06062CF4) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06062CF4) & 2U) == 0) || (((int)*(*(char *volatile *)0x06062CF4) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062CF0) = 0x29210c;
    (*(volatile u16 *)0x06062840) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062CF0) = 0x60a000c;
    (*(volatile u16 *)0x06062840) = (*(volatile s16 *)0x060A0008);
  }
  f_0605F69C();
  f_0605F71C(0x6061898);
  f_0605FC64(0x66,0x200000);
  x006_set_hooks(0x60618e0);
  s1st_DEC0(1);
  uVar1 = f_060606B0();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x060601D8) void sc_card_stile_draw(void)
{
    s1st_05544(0x06062798, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060200) void sc_card_end_draw(void)
{
    s1st_05544(0x060627B8, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EA50(int param_1);

ORIG(0x0605EA50) void f_0605EA50(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - 0xc000;
  iVar2 = *(int *)(param_1 + 0x1c);
  iVar3 = iVar2 / 0x80;
  *(int *)(param_1 + 0x1c) = iVar2 + iVar3;
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar3;
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + iVar3;
  iVar2 = s1st_rand16();
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1f;
  }
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + (short)(iVar2 >> 5);
  iVar2 = s1st_rand16();
  iVar3 = iVar2 / 0x1000;
  *(int *)(param_1 + 0x28) = iVar2 + iVar3 * -0x1000 + (*(int *)(param_1 + 0x28) + 0x1f000);
  iVar2 = s1st_rand16();
  iVar1 = s1st_rand16();
  *(int *)(param_1 + 0x30) = *(int *)(param_1 + 0x30) + (iVar2 - iVar1) * 2;
  return;
}

