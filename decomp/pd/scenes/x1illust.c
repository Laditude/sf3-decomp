/* X1ILLUST.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())0x06005544)
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_decompress ((s32 (*)())0x06012FF8)
#define s1st_load_flush ((s32 (*)())0x06011F7C)
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_0605E9E0 ((s32 (*)())0x0605E9E0)
#define f_06060464 ((s32 (*)())0x06060464)
void f_0605E208(void);
void f_0605E250(void);
void f_0605E2D0(void);
int f_0605E34C(void);
undefined4 f_0605E3DC(void);
void f_0605F15C(void);
void f_0605F19C(undefined4 param_1,int param_2);
void f_0605F260(undefined4 param_1,int param_2);

ORIG(0x0605E208) void f_0605E208(void)
{
  if ((*(volatile s8 *)0x0606710A) != '\0') {
    s1st_05544(0x6060bcc,(*(volatile u32 *)0x06023A18) + 0xa0000);
    s1st_05544(0x6060bec,(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  return;
}

ORIG(0x0605E250) void f_0605E250(void)
{
  if ((*(volatile s16 *)0x06067100) == 0) {
    x022_fade_color(-0x80,-0x80,-0x80);
  }
  if ((*(volatile s16 *)0x06067100) < 10) {
    (*(volatile s16 *)0x06060BDA) = (*(volatile s16 *)0x06060BDA) + 0x18;
    (*(volatile s16 *)0x06060BDE) = (*(volatile s16 *)0x06060BDE) + 0x18;
    (*(volatile s16 *)0x06060BE2) = (*(volatile s16 *)0x06060BE2) + 0x18;
    (*(volatile s16 *)0x06060BE6) = (*(volatile s16 *)0x06060BE6) + 0x18;
  }
  (*(volatile s16 *)0x06067100) = (*(volatile s16 *)0x06067100) + 1;
  if ((*(volatile s16 *)0x06067100) == 10) {
    s1st_task_remove(0x605e250);
    (*(volatile u16 *)0x06067108) = 1;
  }
  return;
}

ORIG(0x0605E2D0) void f_0605E2D0(void)
{
  if ((*(volatile s16 *)0x06067100) == 10) {
    x022_fade_color(0,0,0);
  }
  if (0 < (*(volatile s16 *)0x06067100)) {
    (*(volatile s16 *)0x06060BDA) = (*(volatile s16 *)0x06060BDA) + -0x18;
    (*(volatile s16 *)0x06060BDE) = (*(volatile s16 *)0x06060BDE) + -0x18;
    (*(volatile s16 *)0x06060BE2) = (*(volatile s16 *)0x06060BE2) + -0x18;
    (*(volatile s16 *)0x06060BE6) = (*(volatile s16 *)0x06060BE6) + -0x18;
  }
  (*(volatile s16 *)0x06067100) = (*(volatile s16 *)0x06067100) + -1;
  if ((*(volatile s16 *)0x06067100) == 0) {
    s1st_task_remove(0x605e2d0);
    (*(volatile u16 *)0x06067108) = 0;
  }
  return;
}

ORIG(0x0605E34C) int f_0605E34C(void)
{
  int iVar1;
  
  if ((0 < (*(volatile s16 *)0x060670F0)) && ((*(volatile s8 *)0x0606710A) == '\x01')) {
    (*(volatile s16 *)0x060670F0) = (*(volatile s16 *)0x060670F0) + -1;
  }
  iVar1 = (int)(*(volatile s16 *)0x060670FC);
  if ((iVar1 == 1) || ((*(volatile s16 *)0x060670F0) == 0)) {
    if ((*(volatile s16 *)0x060670FE) < 1) {
      iVar1 = s1st_task_remove(0x605e34c);
    }
    else {
      (*(volatile s16 *)0x06060BFA) = (*(volatile s16 *)0x06060BFA) + 0x18;
      (*(volatile s16 *)0x06060BFE) = (*(volatile s16 *)0x06060BFE) + 0x18;
      (*(volatile s16 *)0x06060C02) = (*(volatile s16 *)0x06060C02) + 0x18;
      (*(volatile s16 *)0x06060C06) = (*(volatile s16 *)0x06060C06) + 0x18;
      (*(volatile s16 *)0x060670FE) = (*(volatile s16 *)0x060670FE) + -1;
    }
  }
  return iVar1;
}

ORIG(0x0605E3DC) undefined4 f_0605E3DC(void)
{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  
  (*(volatile u32 *)0x060670F8) = 0xfffffc19;
  (*(volatile u16 *)0x06067100) = 0;
  (*(volatile u16 *)0x06067108) = 0;
  (*(volatile u16 *)0x06060BD8) = 0xfee0;
  (*(volatile u16 *)0x06060BDA) = 0xfe4c;
  (*(volatile u16 *)0x06060BDC) = 0xffdf;
  (*(volatile u16 *)0x06060BDE) = 0xfe4c;
  (*(volatile u16 *)0x06060BE0) = 0xffdf;
  (*(volatile u16 *)0x06060BE2) = 0xfef3;
  (*(volatile u16 *)0x06060BE4) = 0xfee0;
  (*(volatile u16 *)0x06060BE6) = 0xfef3;
  (*(volatile u16 *)0x06060BF8) = 0xfec8;
  (*(volatile u16 *)0x06060BFA) = 0xffd8;
  (*(volatile u16 *)0x06060BFC) = 0xff27;
  (*(volatile u16 *)0x06060BFE) = 0xffd8;
  (*(volatile u16 *)0x06060C00) = 0xff27;
  (*(volatile u16 *)0x06060C02) = 0xffef;
  (*(volatile u16 *)0x06060C04) = 0xfec8;
  (*(volatile u16 *)0x06060C06) = 0xffef;
  (*(volatile u16 *)0x060670F0) = 0xb4;
  (*(volatile u16 *)0x060670FE) = 100;
  (*(volatile u16 *)0x060670FC) = 0;
  (*(volatile u8 *)0x0606710A) = 0;
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_dma_copy(0x25f00600,0x6060f24,0x200);
  iVar1 = s1st_vdp1_slot_find_free();
  pcVar3 = (char *)0x60b0000;
  uVar2 = s1st_vdp1_slot_alloc(iVar1,0x100,0xa0,2,0x60b0000,0);
  s1st_decompress(0x6061124,0x60b0000);
  iVar1 = 0;
  do {
    if (*pcVar3 == -2) {
      *pcVar3 = -0x1d;
    }
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < (int)0xa000);
  s1st_dma_copy(uVar2,0x60b0000,0xa000);
  (*(volatile u16 *)0x06060BD4) = (undefined2)(uVar2 >> 3);
  s1st_dma_copy(0x25f00800,0x6065ce8,0x200);
  iVar1 = s1st_vdp1_slot_find_free();
  pcVar3 = (char *)0x60b0000;
  uVar2 = s1st_vdp1_slot_alloc(iVar1,0x60,0x18,2,0x60b0000,0);
  s1st_decompress(0x6065ee8,0x60b0000);
  iVar1 = 0;
  do {
    if (*pcVar3 == -2) {
      *pcVar3 = -0x1d;
    }
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 0x900);
  s1st_dma_copy(uVar2,0x60b0000,0xa0f);
  (*(volatile u16 *)0x06060BF4) = (undefined2)(uVar2 >> 3);
  iVar1 = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc(iVar1,0x78,0x3c,2,0x60b0000,0x40);
  s1st_09D0C(-7,0);
  s1st_09D0C(-5,0);
  (*(code *)0x2431298)(0xb6,0x6066ce0,0,0x400);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  (*(volatile u32 *)0x060670E4) = f_06060464(0,0);
  s1st_wait_frames(5);
  s1st_callbacks_reset();
  s1st_wait_frames(1);
  s1st_task_add(0x605e208,0x100);
  if ((*(volatile u32 *)0x060670E4) != -1) {
    (*(volatile u32 *)0x06067104) = (*(volatile u32 *)0x06066CE0);
    s1st_task_add(0x605e34c,0x100);
    do {
      f_0605E9E0(0xb6,0xffffffff,0xffffffff);
      (*(volatile u32 *)0x060670E4) = f_06060464((*(volatile u32 *)0x060670F8),1);
    } while ((*(volatile u32 *)0x060670E4) != -1);
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605E06C(0x10000,0x10000);
  s1st_callbacks_reset();
  (*(code *)0x24312a0)(0xb7,0x2d0000);
  x002_scene_load_files(0xc);
  s1st_load_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F15C) void f_0605F15C(void)
{
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    s1st_dma_copy(0x25e00000,0x210000,0x7fc00);
    s1st_task_remove(0x605f15c);
  }
  return;
}

ORIG(0x0605F19C) void f_0605F19C(undefined4 param_1,int param_2)
{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(param_2 * 8 + 0x6066cf0);
  uVar1 = *(undefined4 *)(param_2 * 8 + 0x6066cf4);
  if (param_2 != (*(volatile u32 *)0x060670F8)) {
    if ((*(volatile s16 *)0x060670E0) != (*(volatile s16 *)0x0606710C)) {
      s1st_load_flush();
    }
    (*(volatile s16 *)0x0606710C) = (*(volatile s16 *)0x060670E0);
    (*(code *)0x24312a8)(param_1,0x290000,uVar2,uVar1);
  }
  s1st_decompress(0x290000,0x210000);
  s1st_DEC0(0x10000);
  s1st_task_add(0x605f15c,0);
  s1st_wait_frames(2);
  s1st_DEC0(1);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,2);
  return;
}

ORIG(0x0605F260) void f_0605F260(undefined4 param_1,int param_2)
{
  undefined4 uVar1;
  
  uVar1 = (*(code *)0x24312a8)
                    (param_1,0,*(undefined4 *)(param_2 * 8 + 0x6066cf0),
                     *(undefined4 *)(param_2 * 8 + 0x6066cf4));
  return;
}

