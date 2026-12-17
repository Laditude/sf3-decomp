/* X1ILLUST.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the window: OPT_WIDESCREEN_352 at 352, the PC widened by its pad (WIDE_WIN_X0, WIDE_WIN_X1, WIDE_CX) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605E9E0 ((s32 (*)())FN(0x0605E9E0))
#define f_06060464 ((s32 (*)())FN(0x06060464))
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
    s1st_task_remove(FN(0x0605E250));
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
    s1st_task_remove(FN(0x0605E2D0));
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
      iVar1 = s1st_task_remove(FN(0x0605E34C));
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
  bank_pd_file_load_part(0xb6,0x6066ce0,0,0x400);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  (*(volatile u32 *)0x060670E4) = f_06060464(0,0);
  s1st_wait_frames(5);
  s1st_callbacks_reset();
  s1st_wait_frames(1);
  s1st_task_add(FN(0x0605E208),0x100);
  if ((*(volatile u32 *)0x060670E4) != -1) {
    (*(volatile u32 *)0x06067104) = (*(volatile u32 *)0x06066CE0);
    s1st_task_add(FN(0x0605E34C),0x100);
    do {
      f_0605E9E0(0xb6,0xffffffff,0xffffffff);
      (*(volatile u32 *)0x060670E4) = f_06060464((*(volatile u32 *)0x060670F8),1);
    } while ((*(volatile u32 *)0x060670E4) != -1);
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605E06C(0x10000,0x10000);
  s1st_callbacks_reset();
  bank_pd_file_load_wait(0xb7,0x2d0000);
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
    s1st_task_remove(FN(0x0605F15C));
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
    bank_pd_file_load_part_wait(param_1,0x290000,uVar2,uVar1);
  }
  s1st_decompress(0x290000,0x210000);
  s1st_DEC0(0x10000);
  s1st_task_add(FN(0x0605F15C),0);
  s1st_wait_frames(2);
  s1st_DEC0(1);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,2);
  return;
}

ORIG(0x0605F260) void f_0605F260(undefined4 param_1,int param_2)
{
  undefined4 uVar1;
  
  uVar1 = bank_pd_file_load_part_wait
                    (param_1,0,*(undefined4 *)(param_2 * 8 + 0x6066cf0),
                     *(undefined4 *)(param_2 * 8 + 0x6066cf4));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_9CF8 ((s32 (*)())FN1ST(0x06009CF8))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_A2A0 ((s32 (*)())FN1ST(0x0600A2A0))
#define s1st_CB28 ((s32 (*)())FN1ST(0x0600CB28))
#define s1st_CCD4 ((s32 (*)())FN1ST(0x0600CCD4))
#define s1st_CF84 ((s32 (*)())FN1ST(0x0600CF84))
#define s1st_CFA8 ((s32 (*)())FN1ST(0x0600CFA8))
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_D114 ((s32 (*)())0x0600D114)
#define s1st_DED0 ((s32 (*)())FN1ST(0x0600DED0))
#define s1st_DF7C ((s32 (*)())FN1ST(0x0600DF7C))
#define s1st_DFEC ((s32 (*)())FN1ST(0x0600DFEC))
#define s1st_E06C ((s32 (*)())FN1ST(0x0600E06C))
#define s1st_E078 ((s32 (*)())FN1ST(0x0600E078))
#define s1st_E0EC ((s32 (*)())FN1ST(0x0600E0EC))
#define s1st_E0FC ((s32 (*)())FN1ST(0x0600E0FC))
#define s1st_E158 ((s32 (*)())FN1ST(0x0600E158))
#define s1st_E16C ((s32 (*)())FN1ST(0x0600E16C))
#define s1st_E178 ((s32 (*)())FN1ST(0x0600E178))
#define s1st_E184 ((s32 (*)())FN1ST(0x0600E184))
#define s1st_E19A ((s32 (*)())FN1ST(0x0600E19A))
#define s1st_E1C8 ((s32 (*)())FN1ST(0x0600E1C8))
#define s1st_E1D0 ((s32 (*)())FN1ST(0x0600E1D0))
#define s1st_E1D8 ((s32 (*)())FN1ST(0x0600E1D8))
#define s1st_E1E4 ((s32 (*)())FN1ST(0x0600E1E4))
#define s1st_E274 ((s32 (*)())FN1ST(0x0600E274))
#define s1st_E280 ((s32 (*)())FN1ST(0x0600E280))
#define s1st_E28C ((s32 (*)())FN1ST(0x0600E28C))
#define s1st_E29C ((s32 (*)())FN1ST(0x0600E29C))
#define s1st_E2AC ((s32 (*)())FN1ST(0x0600E2AC))
#define s1st_E2B8 ((s32 (*)())FN1ST(0x0600E2B8))
#define s1st_E368 ((s32 (*)())FN1ST(0x0600E368))
#define s1st_E41C ((s32 (*)())FN1ST(0x0600E41C))
#define s1st_E4CC ((s32 (*)())FN1ST(0x0600E4CC))
#define s1st_E5EC ((s32 (*)())FN1ST(0x0600E5EC))
#define s1st_E6BC ((s32 (*)())FN1ST(0x0600E6BC))
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define FUN_0600e708 ((s32 (*)())FN1ST(0x0600E708))
s32 f_0605E084(u32 param_1);
s32 f_0605E08C(u32 param_1);
s32 f_0605E152(u32 param_1);
#define f_0605F284 ((s32 (*)())FN(0x0605F284))
#undef f_0605E06C
#undef f_0605E9E0
void f_0605E06C(u32 param_1,u32 param_2);
void f_0605E078(u32 param_1);
int f_0605E1B4(int param_1);
void f_0605E74C(void);
void f_0605E9E0(undefined4 param_1,int param_2,int param_3);

#define GBR32(off) (*(volatile u32 *)((u8 *)__builtin_thread_pointer() + (off)))
ORIG(0x0605E06C) void f_0605E06C(u32 param_1,u32 param_2)
{
  GBR32(0x138) = param_1;
  GBR32(0x13c) = param_2;
}

#define GBR32(off) (*(volatile u32 *)((u8 *)__builtin_thread_pointer() + (off)))
ORIG(0x0605E078) void f_0605E078(u32 param_1)
{
  GBR32(0x16c) = (param_1 >> 1) | 0x80000000;
}

#define GBR8(off)  (*(volatile u8 *)((u8 *)__builtin_thread_pointer() + (off)))
#define GBR16(off) (*(volatile u16 *)((u8 *)__builtin_thread_pointer() + (off)))
ORIG(0x0605E1B4) int f_0605E1B4(int param_1)
{
  u16 uVar1;
  int iVar2;
  u8 bVar3;

  bVar3 = GBR8(0xb0) & 0x7f;
  if (param_1 != 0) {
    if ((bVar3 & 0x10) != 0) {
      GBR8(0xb0) = bVar3;
      return 0;
    }
    uVar1 = GBR16(0x12);
    if (((*(volatile s16 *)0x25D00010) & 2) == 0) {
      GBR16(0x12) = 0x303;
      (*(volatile u16 *)0x25D00002) = 3;
      while (((*(volatile s16 *)0x25D00010) & 2) == 0) {
        iVar2 = 0x7f;
        do {
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        GBR8(0x13) = 3;
      }
      GBR16(0x12) = uVar1;
    }
    bVar3 = bVar3 | 0x80;
  }
  GBR8(0xb0) = bVar3;
  return 1;
}

ORIG(0x0605E74C) void f_0605E74C(void)
{
  u32 pipe_frame[16];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  dword dVar6;
  int a0;
  
  (*(int *)((u8 *)pipe_frame + 0x10)) = 0;
  if (((*(volatile s16 *)0x060214AC) & 0x400) != 0) {
    (*(volatile s32 *)0x060670E8) = 0xffc00000;
    (*(volatile s32 *)0x060670EC) = 0x180000;
    (*(volatile s32 *)0x060670F4) = 0;
    goto LAB_0605e82c;
  }
  if (((*(volatile s16 *)0x060214AC) & 0x2000) == 0) {
    if (((*(volatile s16 *)0x060214AC) & 0x1000) != 0) {
      dVar6 = 0xfff80000;
      goto LAB_0605e79e;
    }
  }
  else {
    dVar6 = 0x80000;
LAB_0605e79e:
    (*(volatile s32 *)0x060670EC) = (*(volatile s32 *)0x060670EC) + dVar6;
  }
  if (((int)(short)(*(volatile s16 *)0x060214AC) & 0x8000U) == 0) {
    if (((*(volatile s16 *)0x060214AC) & 0x4000) != 0) {
      dVar6 = 0xfff80000;
      goto LAB_0605e7c4;
    }
  }
  else {
    dVar6 = 0x80000;
LAB_0605e7c4:
    (*(volatile s32 *)0x060670E8) = (*(volatile s32 *)0x060670E8) + dVar6;
  }
  if (((*(volatile s16 *)0x060214AC) & 0x80) == 0) {
    if ((((*(volatile s16 *)0x060214AC) & 8) != 0) && (0 < (*(volatile s32 *)0x060670F4))) {
      (*(volatile s32 *)0x060670F4) = (*(volatile s32 *)0x060670F4) + -0x400;
    }
  }
  else if ((*(volatile s32 *)0x060670F4) < (int)0xc000) {
    (*(volatile s32 *)0x060670F4) = (*(volatile s32 *)0x060670F4) + 0x400;
  }
LAB_0605e82c:
  s1st_15676();
  iVar1 = s1st_slDivFX(0x10000 - (*(volatile s32 *)0x060670F4),0x10000);
  s1st_slScale(iVar1,iVar1,iVar1);
  s1st_slCalcPoint(0x1000000,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
  s1st_15650();
  iVar1 = (*(int *)((u8 *)pipe_frame + 0x0)) + -0x1000000;
  if (iVar1 < 0) {
    iVar1 = (*(int *)((u8 *)pipe_frame + 0x0)) + -0xff0001;
  }
  (*(int *)((u8 *)pipe_frame + 0x4)) = (int)(short)((uint)iVar1 >> 0x10);
  if (0x40 < (*(int *)((u8 *)pipe_frame + 0x4))) {
    (*(int *)((u8 *)pipe_frame + 0x4)) = 0x40;
  }
  (*(int *)((u8 *)pipe_frame + 0xC)) = s1st_slMulFX(0x1400000,(*(volatile s32 *)0x060670F4));
  (*(int *)((u8 *)pipe_frame + 0x10)) = s1st_slMulFX(0xe00000,(*(volatile s32 *)0x060670F4));
  a0 = (*(int *)((u8 *)pipe_frame + 0xC)) + (*(volatile s32 *)0x060670E8);
  iVar1 = (*(int *)((u8 *)pipe_frame + 0x10)) + (*(volatile s32 *)0x060670EC);
  iVar2 = s1st_slMulFX(((*(int *)((u8 *)pipe_frame + 0x4)) + 0x40) * 0x10000,(*(volatile s32 *)0x060670F4));
  iVar3 = s1st_slMulFX(0x2000000,(*(volatile s32 *)0x060670F4));
  iVar5 = (*(int *)((u8 *)pipe_frame + 0x4)) + 0x40;
  iVar4 = s1st_slMulFX((0x40 - (*(int *)((u8 *)pipe_frame + 0x4))) * 0x10000,(*(volatile s32 *)0x060670F4));
  iVar4 = ((*(int *)((u8 *)pipe_frame + 0x4)) + -0x40) * 0x10000 + iVar4;
  iVar2 = iVar2 + iVar5 * -0x10000 + iVar3;
  if ((*(int *)((u8 *)pipe_frame + 0x4)) < 0x40) {
    iVar2 = iVar4;
  }
  (*(int *)((u8 *)pipe_frame + 0x14)) = s1st_slMulFX(0xfff80000,(*(volatile s32 *)0x060670F4));
  iVar3 = s1st_slMulFX(0x1c00000,(*(volatile s32 *)0x060670F4));
  (*(int *)((u8 *)pipe_frame + 0x14)) = (*(int *)((u8 *)pipe_frame + 0x14)) + iVar3 + 0x400000;
  iVar3 = s1st_slMulFX(0x80000,(*(volatile s32 *)0x060670F4));
  iVar3 = iVar3 + -0x80000;
  if ((a0 < iVar4) || (iVar4 = iVar2, iVar2 < a0)) {
    (*(volatile s32 *)0x060670E8) = iVar4 - (*(int *)((u8 *)pipe_frame + 0xC));
    a0 = iVar4;
  }
  if ((iVar1 < iVar3) || (iVar3 = (*(int *)((u8 *)pipe_frame + 0x14)), (*(int *)((u8 *)pipe_frame + 0x14)) < iVar1)) {
    (*(volatile s32 *)0x060670EC) = iVar3 - (*(int *)((u8 *)pipe_frame + 0x10));
    iVar1 = iVar3;
  }
  s1st_A234(a0,iVar1);
  f_0605E06C(0x10000U - (*(volatile s32 *)0x060670F4),0x10000U - (*(volatile s32 *)0x060670F4));
  s1st_CCD4((u16)(0x40U - (*(int *)((u8 *)pipe_frame + 0x4)) & 0xffff),8,(u16)((*(int *)((u8 *)pipe_frame + 0x4)) + 0x23fU & 0xffff),0x1b7);
  return;
}

ORIG(0x0605E9E0) void f_0605E9E0(undefined4 param_1,int param_2,int param_3)
{
  bool bVar1;
  ushort uVar2;
  bool bVar3;
  bool bVar4;
  undefined4 uVar5;
  dword a0;
  int iVar6;
  int iVar7;
  int iVar8;
  
  bVar4 = false;
  bVar3 = true;
  (*(volatile s16 *)0x060670E0) = 1;
  (*(volatile u16 *)0x0606710C) = 1;
  (*(volatile u32 *)0x06023AF4) = 4;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),4);
  s1st_fade_wait();
  if ((*(volatile s32 *)0x060670E4) != (*(volatile u32 *)0x060670F8)) {
    /* 2026-12-08 (wc1): the original's call (0x0605EA2C) holds r5 = the word it just compared, [0x060670E4]; f_0605F260 reads two parameters and the draft passed one */
    ((s32 (*)())f_0605F260)(param_1,(*(volatile s32 *)0x060670E4));
  }
  s1st_set_sys_byte(-5,2);
  (*(volatile u32 *)0x060670E8) = 0xffc00000;
  (*(volatile u32 *)0x060670EC) = 0x180000;
  (*(volatile u32 *)0x060670F4) = 0;
  f_0605E078(0x25e7fe00);
  s1st_DED0(0x25e7fe00,0x8000);
  bVar1 = DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) != '\0';
  if (bVar1) {
    (*(volatile s8 *)0x06023A1E) = '\0';
    (*(volatile u8 *)0x06023AC2) = 0;
  }
  f_0605E152(WIDE_352 ? 0x1C : 0x18);   /* 640 x 448 interlaced; OPT_WIDESCREEN_352: 704 x 448 (SGL refuses a mode of the other clock) */
  FUN_0600e708();
  f_0605E08C(0);
  FUN_0600e708();
  f_0605E1B4(0);
  s1st_E5EC(0,8,0x27f,0x1b7,0x800,0x140,0xe0);
  s1st_CCD4(0x40,8,0x23f,0x1b7);
  WIDE_BARS(1);   /* the PC's widescreen (W2): the illustration (640 x 448, its window 0x40-0x23F) at 4:3 with black side bars */
  s1st_CB28(1,0xc);
  s1st_DEC0(0x10000);
  s1st_A2A0(0);
  s1st_E16C(0x30,0);
  s1st_CF84(0x30,6,0x25e00000);
  s1st_A234(0,0);
  s1st_A2A0(1);
  s1st_DEC0(0x10000);
  s1st_09D0C(1,2);
  if (param_2 == -1) {
    param_2 = 0;
  }
  if (param_3 == -1) {
    param_3 = (*(volatile s32 *)0x06067104) + -1;
  }
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  (*(volatile u32 *)0x06023AF0) = 1;
  (*(volatile u8 *)0x0606710A) = 1;
  s1st_task_add(FN(0x0605E74C),0x100);
  iVar8 = (*(volatile u32 *)0x06060B40);
  if ((*(volatile u32 *)0x06060B40) == -1) {
    iVar8 = 2;
  }
  (*(volatile u32 *)0x06023AF4) = 0xf;
  do {
    do {
      iVar6 = param_2;
      if (bVar3) {
        iVar6 = (*(volatile s32 *)0x060670E4);
      }
      if (bVar4) {
        s1st_A2A0(0);
        (*(volatile u8 *)0x0606710A) = 0;
        (*(volatile s16 *)0x06067100) = 0;
        (*(volatile s16 *)0x06067108) = 0;
        (*(volatile u16 *)0x06060BD8) = 0xfee0;
        (*(volatile u16 *)0x06060BDA) = 0xfe4c;
        (*(volatile u16 *)0x06060BDC) = 0xffdf;
        (*(volatile u16 *)0x06060BDE) = 0xfe4c;
        (*(volatile u16 *)0x06060BE0) = 0xffdf;
        (*(volatile u16 *)0x06060BE2) = 0xfef3;
        (*(volatile u16 *)0x06060BE4) = 0xfee0;
        (*(volatile u16 *)0x06060BE6) = 0xfef3;
        s1st_task_remove(FN(0x0605E74C));
        s1st_task_remove(FN(0x0605E250));
        s1st_task_remove(FN(0x0605E2D0));
        s1st_wait_frames(1);
        if (bVar1) {
          (*(volatile s8 *)0x06023A1E) = '\x01';
          (*(volatile u8 *)0x06023AC2) = 1;
        }
        f_0605E08C(1);
        FUN_0600e708();
        f_0605E152(WIDE_MODE);
        FUN_0600e708();
        f_0605E1B4(1);
        s1st_E5EC(WIDE_WIN_X0,8,WIDE_WIN_X1,0xe7,0x800,WIDE_CX,0x78);
        s1st_CCD4(0,8,WIDE_X1,0xe7);
        WIDE_BARS(0);
        s1st_CB28(5,0xc);
        s1st_CB28(1,0xc);
        f_0605E078(0x25e59e00);
        s1st_DED0(0x25e59e00,0x8000);
        s1st_E16C(0x10,0);
        s1st_CF84(0x10,2,0x25e60000);
        s1st_9CF8(1,5);
        s1st_D114(0x25e59000);
        s1st_D108(1,0);
        s1st_E16C(0x10,0);
        s1st_E1E4(0x25e60000,0,0xc000);
        s1st_E274(1);
        s1st_E2B8(0x25e5c000,0x25e5c000,0x25e5c000,0x25e5c000);
        s1st_D108(1,0);
        s1st_CFA8(0x10,2,0);
        s1st_DF7C(0x25e3fe00);
        s1st_DFEC(0x25e20000);
        s1st_E06C(0);
        s1st_E078(0x25e20000,0x61);
        s1st_E0EC(0);
        s1st_E0FC(0x25e20000,0x61);
        s1st_E158(2);
        s1st_E178(0x10,0);
        s1st_E184(0x10,0);
        s1st_E19A(0x10,0);
        s1st_E280(0);
        s1st_E28C(0);
        s1st_E29C(0);
        s1st_E2AC(4);
        s1st_E368(0x5a000,0x5a000,0x5a000,0x5a000);
        s1st_E41C(0x58000,0x58000,0x58000,0x58000);
        s1st_E4CC(0x58000,0x58000,0x58000,0x58000);
        s1st_E1C8(0x42000,0,0xc000);
        s1st_E1D0(0x40000,0,0xc000);
        s1st_E1D8(0x40000,0,0xc000);
        bank_pd_file_load_wait(0x99,0x25e40000);
        uVar5 = f_0605F284();
        bank_pd_file_load_wait(uVar5,0x2e0000);
        s1st_wait_frames(1);
        s1st_debug_mark();
        x003_text_graphics_load();
        x003_text_init(0);
        s1st_wait_frames(1);
        s1st_A2A0(0x17);
        s1st_09D0C(1,0);
        s1st_09D0C(5,0);
        s1st_DEC0(2);
        s1st_DEC0(4);
        s1st_E6BC(2);
        (*(volatile u32 *)0x06023AF4) = 0x1e;
        (*(volatile u32 *)0x06023AF0) = 0x5f;
        s1st_set_sys_byte(-5,0);
        s1st_load_flush();
        return;
      }
    } while (param_3 < iVar6);
    do {
      if (bVar4) break;
      f_0605F19C(param_1,iVar6);
      if ((*(volatile s16 *)0x060670E0) == 0) {
        iVar7 = iVar6 + -1;
        if (iVar6 + -1 < param_2) {
          iVar7 = param_3;
        }
      }
      else {
        iVar7 = iVar6 + 1;
        if (param_3 < iVar6 + 1) {
          iVar7 = param_2;
        }
      }
      f_0605F260(param_1,iVar7);
      s1st_wait_frames(4);
      iVar7 = 0;
      bVar3 = false;
      (*(volatile u32 *)0x060670F8) = iVar6;
      if (0 < iVar8) {
        do {
          s1st_11560();
          uVar2 = (*(volatile s16 *)0x060214AE) & 0x100;
          if (((*(volatile s16 *)0x060214AE) & 0xa00) != 0) {
            (*(volatile u16 *)0x060670FC) = 1;
          }
          if ((((*(volatile s16 *)0x06067108) == 0) && ((*(volatile s16 *)0x06067100) == 0)) && (uVar2 != 0)) {
            s1st_sound_cmd(0x203);
            bVar4 = true;
            break;
          }
          if ((((*(volatile s16 *)0x060214AE) & 0xa00) != 0) || (uVar2 != 0)) {
            if (((*(volatile s16 *)0x06067108) == 0) && (((*(volatile s16 *)0x06067100) == 0 && (uVar2 == 0)))) {
              s1st_sound_cmd(0x203);
              a0 = FN(0x0605E250);
            }
            else {
              if (((*(volatile s16 *)0x06067108) != 1) || ((*(volatile s16 *)0x06067100) != 10)) goto LAB_0605ed14;
              s1st_sound_cmd(0x203);
              a0 = FN(0x0605E2D0);
            }
            s1st_task_add(a0,0x100);
          }
LAB_0605ed14:
          if (param_2 != param_3) {
            if (((*(volatile s16 *)0x060214AE) & 0x10) != 0) {
              s1st_sound_cmd(0x201);
              (*(volatile s16 *)0x060670E0) = 1;
              break;
            }
            if (((*(volatile s16 *)0x060214AE) & 0x20) != 0) {
              iVar6 = iVar6 + -2;
              s1st_sound_cmd(0x201);
              if (iVar6 < param_2 + -1) {
                iVar6 = param_3 + -1;
              }
              (*(volatile s16 *)0x060670E0) = 0;
              break;
            }
          }
          if ((*(volatile u32 *)0x06060B40) == -1) {
            iVar7 = 0;
          }
          s1st_wait_frames(1);
          iVar7 = iVar7 + 1;
        } while (iVar7 < iVar8);
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 <= param_3);
  } while( true );
}

/* ---- 22 Nov 2026: the last three functions of the file, from the disassembly (the original's SHC code, GBR = SGL's work
 * area 0x060FFC00). 0x0605E152 and 0x0605E08C both take a display number (0-31: bit 4 the second screen, bit 3
 * interlace) and return 1, or 0 when it does not match the screen mode in GBR+0xB0 (bit 2 apart); the table at 0x0600D550
 * holds a word per number (the frame buffer size in its high half). The original is one run of code: 0x0605E084 (calls
 * 0x0605E152, then falls into 0x0605E08C: the library's habit of a second entry 8 bytes in; nothing calls the first
 * entry, 0x0605E08C is called by 0x0605E9E0), the two functions sharing a literal pool after 0x0605E152. ---- */
#define GBR8(off)  (*(volatile u8 *)((u8 *)__builtin_thread_pointer() + (off)))
#define GBR16(off) (*(volatile u16 *)((u8 *)__builtin_thread_pointer() + (off)))
#define GBR32(off) (*(volatile u32 *)((u8 *)__builtin_thread_pointer() + (off)))

/* the entry at +0: 0x0605E152 for the display, then 0x0605E08C's set-up for it (its mask and compare make the same r4) */
ORIG(0x0605E084) s32 f_0605E084(u32 param_1)
{
  f_0605E152(param_1);
  return f_0605E08C(param_1);
}

/* the display's VDP1 and frame set-up: VDP1's TVMR (bit 3 of the mode byte) and FBCR (bit 4 << 3 of the number), a command
 * block at the pointer in GBR+0x48 (16, 0x3FFF, 0, then the frame size words from the table; the pointer moves 28 on), the
 * size words into GBR+0x68, 0x78, 0x7C, 0x80, 0x84, 0x90, 0x98 and VDP1's command 5 word at 0x25C00014. The original then
 * waits for VDP2's vertical blank (0x25F80004 bit 1) and steps the frame counters GBR+0x12 / 0x13 when the number's bit 3 is
 * set and the byte 16 and 8 shared a bit: its test is made against r6 = 16 (set earlier), so that branch never runs (the
 * C leaves it out) */
ORIG(0x0605E08C) s32 f_0605E08C(u32 param_1)
{
  u32 mode, t, v, q, k;
  u32 *cmd;
  param_1 &= 31;
  mode = (s32)(s8)GBR8(0xb0);
  if (((param_1 ^ mode) & 4) != 0)
    return 0;
  k = -41;
  __asm__ volatile("" : "+r"(k));                    /* (the mask as `mov #-41`, not a literal word) */
  GBR16(0x1a0) = (u16)(((s32)(s16)GBR16(0x1a0) & k) | (param_1 & 8));
  v = (GBR8(0xb0) & 0x80) | param_1;
  if ((v & 0x10) != 0)
    v &= 0x7f;
  GBR8(0xb0) = (u8)v;
  (*(volatile u16 *)0x25d00000) = (v >> 3) & 1;
  (*(volatile u16 *)0x25d00002) = (param_1 >> 1) & 8;
  cmd = (u32 *)GBR32(0x48);
  cmd[0] = 0x10;
  cmd[1] = 0x3fff;
  t = ((volatile u32 *)0x0600d550)[param_1];
  cmd[2] = 0;
  GBR32(0x68) = t & 0xffff0000;
  cmd[6] = t & 0xffff0000;
  cmd[5] = 12;
  k = 0x10001;
  GBR32(0x78) = k - 1 - t;
  cmd[4] = t;
  GBR32(0x90) = t;
  GBR32(0x80) = t + t;
  GBR32(0x84) = t + t;
  cmd[3] = t + t - k;
  GBR32(0x7c) = t - k;
  q = GBR32(0x304);
  GBR32(0x98) = ((q << 16) | (q >> 16)) + t;
  (*(volatile u32 *)0x25c00014) = t + t - k;
  GBR32(0x48) = (u32)cmd + 28;
  (*(volatile u16 *)0x21000000) = (u16)((u32)cmd + 28);
  return 1;
}

/* the display's mode check and table: the number's bit 4 clears the mode byte's bit 7; GBR+0xC1 takes the byte at
 * 0x0600D5D0 + the number; the first word of the display's table row (its high half) goes to the four halfwords 0x060FFE54,
 * +8, +0x68 and +0x70 */
ORIG(0x0605E152) s32 f_0605E152(u32 param_1)
{
  u32 mode, t;
  param_1 &= 31;
  mode = (s32)(s8)GBR8(0xb0);
  if (((param_1 ^ mode) & 4) != 0)
    return 0;
  if ((param_1 & 0x10) != 0)
    GBR8(0xb0) = (u8)(mode & 0x7f);
  GBR8(0xc1) = *(volatile u8 *)(0x0600d5d0 + param_1);
  t = ((volatile u32 *)0x0600d550)[param_1];
  (*(volatile u16 *)0x060ffe54) = t >> 16;
  (*(volatile u16 *)0x060ffe5c) = t >> 16;
  (*(volatile u16 *)0x060ffebc) = t >> 16;
  (*(volatile u16 *)0x060ffec4) = t >> 16;
  return 1;
}
