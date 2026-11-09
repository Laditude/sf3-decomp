/* X1BTL52.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09D0C ((s32 (*)())0x06009D0C)
#define s1st_09D28 ((s32 (*)())0x06009D28)
#define s1st_09D50 ((s32 (*)())0x06009D50)
#define s1st_0A274 ((s32 (*)())0x0600A274)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_E590 ((s32 (*)())0x0600E590)
#define s1st_cos ((s32 (*)())0x060057E0)
#define s1st_decompress ((s32 (*)())0x06012FF8)
#define s1st_memcpy ((s32 (*)())0x06020F08)
#define x006_gouraud_set ((s32 (*)())0x06043E20)
#define x006_light_get ((s32 (*)())0x06043E5C)
#define FUN_06020df2 ((s32 (*)())0x06020DF2)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_06061904 ((s32 (*)())FN(0x06061904))
#define f_06061B08 ((s32 (*)())FN(0x06061B08))
#define f_06061B78 ((s32 (*)())FN(0x06061B78))
#define f_06062DE4 ((s32 (*)())FN(0x06062DE4))
#define f_06062FAC ((s32 (*)())FN(0x06062FAC))
undefined4 f_0605E0F0(void);
void f_0605E168(void);
void f_0605E1D0(void);
uint f_0605E21C(void);
void f_0605E2AC(void);
void f_0605E360(int param_1);
void f_0605E398(int param_1);
void f_0605F050(void);
void f_0605F0E4(undefined4 param_1,int param_2,int param_3,int param_4);
void f_06061108(void);
void f_0606114C(void);
void f_06061228(void);
void f_0606129C(void);
int f_0606133C(void);
void f_06061594(void);
void f_060619F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_06063168(int param_1,int param_2,int param_3);

ORIG(0x0605E0F0) undefined4 f_0605E0F0(void)
{
  code *pcVar1;
  
  (*(volatile u8 *)0x060B8151) = 0x15;
  (*(volatile u8 *)0x060B8152) = 0x15;
  (*(volatile u8 *)0x060B89D0) = 0x17;
  (*(volatile u8 *)0x060B89D1) = 0x17;
  (*(volatile u8 *)0x060B89D2) = 0x17;
  (*(volatile u8 *)0x060B89D3) = 0x17;
  s1st_sound_cmd(0x22c);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    pcVar1 = (code *)FN(0x0605E3E8);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
      return 0;
    }
    f_06061B78();
    pcVar1 = (code *)FN(0x0605F128);
  }
  (*pcVar1)();
  return 0;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  int iVar1;
  char cVar2;
  byte bVar3;
  ushort *puVar4;
  
  puVar4 = (ushort *)0x60661b0;
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06063874));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1fff;
  }
  cVar2 = (char)iVar1;
  FUN_06020df2();
  bVar3 = cVar2 + 0x10U & 0x1f;
  iVar1 = 0;
  do {
    *puVar4 = (short)(char)bVar3 |
              (ushort)((int)(char)bVar3 << 10) | (ushort)((int)(char)bVar3 << 5);
    iVar1 = iVar1 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar1 < 0x10);
  (*(volatile s16 *)0x06063874) = (*(volatile s16 *)0x06063874) + 0x5b0;
  return;
}

ORIG(0x0605E1D0) void f_0605E1D0(void)
{
  undefined2 uVar1;
  int iVar2;
  undefined2 *puVar3;
  int iVar4;
  
  iVar4 = 0;
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    puVar3 = (undefined2 *)0x60661b0;
    do {
      iVar2 = iVar4 * 2;
      iVar4 = iVar4 + 1;
      uVar1 = *puVar3;
      puVar3 = puVar3 + 1;
      *(undefined2 *)((*(volatile u32 *)0x06066184) + iVar2) = uVar1;
    } while (iVar4 < 0x10);
    s1st_dma_copy((*(volatile u32 *)0x06066154),0x6066160,0x20);
  }
  return;
}

ORIG(0x0605E21C) uint f_0605E21C(void)
{
  int iVar1;
  uint uVar2;
  ushort *puVar3;
  uint uVar4;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06066150));
  iVar1 = (iVar1 + 0x10000U) * (int)(*(volatile s8 *)0x06066152);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1ffff;
  }
  uVar4 = (uint)(char)(short)(iVar1 >> 0x11);
  uVar2 = uVar4 + 0x10 & 0x1f;
  iVar1 = 0;
  puVar3 = (ushort *)0x6066160;
  do {
    *puVar3 = (8U - (short)(char)((int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1) & 0x1f) << 10 |
              0x100 | (ushort)uVar2;
    iVar1 = iVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar1 < 8);
  (*(volatile s16 *)0x06066150) = (*(volatile s16 *)0x06066150) + (*(volatile s16 *)0x060661F0);
  return uVar2;
}

ORIG(0x0605E2AC) void f_0605E2AC(void)
{
  int iVar1;
  word *pwVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06066154) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60b0000,0);
  (*(volatile u32 *)0x06066184) = (*(volatile u32 *)0x06066154) + 0x20;
  f_06061904(0x41,1,(*(volatile u32 *)0x06066154));
  iVar1 = 0;
  pwVar2 = (word *)0x6066160;
  do {
    *pwVar2 = 0x4210;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (3 >= iVar1);
  f_06061904(0x1e,3 < iVar1,(*(volatile u32 *)0x06066154) + 8);
  iVar1 = 4;
  pwVar2 = (word *)0x6066168;
  do {
    *pwVar2 = 0x4210;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 8);
  (*(volatile u8 *)0x06066152) = 8;
  (*(volatile u16 *)0x060661F0) = 0xb60;
  (*(volatile u16 *)0x06066150) = 0;
  return;
}

ORIG(0x0605E360) void f_0605E360(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06063CB4));
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x54) + iVar1 * 2;
  (*(volatile s16 *)0x06063CB4) = (*(volatile s16 *)0x06063CB4) + 0x2d8;
  return;
}

ORIG(0x0605E398) void f_0605E398(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06063CE0));
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x54) + iVar1 * 2;
  (*(volatile s16 *)0x06063CE0) = (*(volatile s16 *)0x06063CE0) + 0x2d8;
  return;
}

ORIG(0x0605F050) void f_0605F050(void)
{
  int iVar1;
  undefined2 *puVar2;
  word *pwVar3;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06066154) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60b0000,0);
  (*(volatile u32 *)0x06066184) = (*(volatile u32 *)0x06066154) + 0x20;
  f_06061904(0x3e,1,(*(volatile u32 *)0x06066154));
  iVar1 = 0;
  puVar2 = (undefined2 *)0x6066160;
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (3 >= iVar1);
  f_06061904(0x41,3 < iVar1,(*(volatile u32 *)0x06066154) + 8);
  iVar1 = 4;
  pwVar3 = (word *)0x6066168;
  do {
    *pwVar3 = 0x4210;
    iVar1 = iVar1 + 1;
    pwVar3 = pwVar3 + 1;
  } while (iVar1 < 8);
  return;
}

ORIG(0x0605F0E4) void f_0605F0E4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int unaff_r9;
  int in_pr;
  
  s1st_sound_cmd(0x259);
  (*(volatile u16 *)0x06066168) = 0x7fff;
  (*(volatile u16 *)0x0606616C) = 0x7fff;
  x012_cost_fill(2,param_2,param_3,param_4,in_pr,unaff_r9);
  (*(volatile u16 *)0x06066168) = 0x4210;
  (*(volatile u16 *)0x0606616C) = 0x4210;
  return;
}

ORIG(0x06061108) void f_06061108(void)
{
  undefined4 pipe_r0;
  
  *(*(u8 *volatile *)0x06066A78) = 0xb;
  f_06061B08(0xc,0x1c,0x19);
  f_0605E06C(0x40);
  s1st_09D0C(5,3);
  pipe_r0 = ((s32 (*)())s1st_set_sys_byte)(5,0x19);
  return;
}

ORIG(0x0606114C) void f_0606114C(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060641AC));
  iVar1 = (iVar1 + 0x10000U) * 2;
  (*(volatile u32 *)0x06065ECC) = (*(volatile u32 *)0x06065ECC) + 0x1b0000U + iVar1;
  (*(volatile u32 *)0x06065ED0) = (*(volatile u32 *)0x06065ED0) + 0xa0000U + iVar1;
  (*(volatile s16 *)0x060641AC) = (*(volatile s16 *)0x060641AC) + 0x400;
  iVar1 = x006_light_get();
  s1st_DEC0(0x10);
  s1st_15620();
  s1st_0A274(iVar1 + 0x68);
  iVar1 = (*(volatile u32 *)0x06065ED0) * -2;
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x060641AC));
  s1st_slTranslate(iVar2 * 0x40,0xffc00000,iVar1);
  s1st_09A64(0x4000);
  s1st_09D28();
  s1st_09D50();
  s1st_15650();
  return;
}

ORIG(0x06061228) void f_06061228(void)
{
  undefined4 uVar1;
  
  *(*(u8 *volatile *)0x06066A78) = 0xf;
  s1st_09D0C(5,2);
  s1st_E590(0x52);
  f_0605E06C(0x50);
  s1st_set_sys_byte(5,0xf);
  uVar1 = f_06061B08(0xffffffed,0xfffffff0,0xfffffff3);
  return;
}

ORIG(0x0606129C) void f_0606129C(void)
{
  u32 pipe_frame[16];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  s1st_memcpy((int)((short *)((u8 *)pipe_frame + 0x0)),0x6061278,0x22);
  iVar4 = 0;
  do {
    sVar1 = *psVar3;
    psVar3 = psVar3 + 1;
    iVar2 = f_06062DE4((int)sVar1);
    *(short *)(iVar2 + 0x66) = (short)iVar4 * 2;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  iVar4 = f_06062DE4(0x400b);
  *(word *)(iVar4 + 8) = 0x8400;
  f_06062FAC(0x400b,0x2500000,0x4100000);
  iVar4 = f_06062DE4(0x400b);
  *(dword *)(iVar4 + 0x10) = 0xffc00000;
  iVar4 = f_06062DE4(0x400b);
  *(dword *)(iVar4 + 0x40) = 0xffc00000;
  s1st_task_add(FN(0x0606133C),0x100);
  return;
}

ORIG(0x0606133C) int f_0606133C(void)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int a0;
  uint uVar1;
  uint uVar2;
  int iVar3;
  int pipe_r0;
  int iVar4;
  short *psVar5;
  int iVar6;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  s1st_memcpy((int)((short *)((u8 *)pipe_frame + 0x0)),0x6061278,0x22);
  if (((*(volatile s16 *)0x060214BA) & 0x40) != 0) {
    (*(volatile s16 *)0x060641AE) = (*(volatile s16 *)0x060641AE) + 0x4000;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x20) != 0) {
    (*(volatile s16 *)0x060641B0) = (*(volatile s16 *)0x060641B0) + 0x4000;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x10) != 0) {
    (*(volatile s16 *)0x060641B2) = (*(volatile s16 *)0x060641B2) + 0x4000;
  }
  s1st_debug_print_hex((int)(*(volatile s16 *)0x060641AE),0x18,0x16);
  s1st_debug_print_hex((int)(*(volatile s16 *)0x060641B0),0x18,0x17);
  s1st_debug_print_hex((int)(*(volatile s16 *)0x060641B2),0x18,0x18);
  iVar6 = 0;
  do {
    a0 = f_06062DE4((int)*psVar5);
    *(short *)(a0 + 6) = (*(volatile s16 *)0x060641AE);
    *(short *)(a0 + 8) = (*(volatile s16 *)0x060641B0);
    *(short *)(a0 + 10) = (*(volatile s16 *)0x060641B2);
    if (((int)0x900000 < *(int *)(a0 + 0x14)) || (*(int *)(a0 + 0x14) == 0)) {
      *(undefined1 *)(a0 + 0x5c) = 3;
      uVar1 = s1st_rand16();
      uVar2 = s1st_rand16();
      uVar1 = uVar1 + ((int)uVar1 / 0x30 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0))
                      * -0x30 +
              uVar2 + ((int)uVar2 / 0x30 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0))
                      * -0x30;
      iVar4 = (((int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1) + -0x40) * 0x10000;
      *(int *)(a0 + 0x10) = iVar4;
      *(int *)(a0 + 0x40) = iVar4;
      uVar1 = s1st_rand16();
      uVar2 = s1st_rand16();
      *(dword *)(a0 + 0x14) = 0x100000;
      uVar1 = uVar1 + ((int)uVar1 / 0x60 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0))
                      * -0x60 +
              uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0))
                      * -0x60;
      iVar4 = (0x30 - ((int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1)) * 0x10000;
      *(int *)(a0 + 0xc) = iVar4;
      *(int *)(a0 + 0x3c) = iVar4;
      *(dword *)(a0 + 0x44) = 0x100000;
      iVar4 = s1st_rand16();
      iVar3 = s1st_rand16();
      uVar1 = iVar4 + iVar3;
      *(uint *)(a0 + 0x1c) =
           (int)uVar1 / 6 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0) + 0x1999;
      (*(int *)((u8 *)pipe_frame + 0x24)) = s1st_rand16();
      iVar4 = s1st_rand16();
      uVar1 = (*(int *)((u8 *)pipe_frame + 0x24)) + iVar4;
      iVar4 = (int)uVar1 / 6 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0) + 0x1999;
      *(int *)(a0 + 0x20) = iVar4;
      *(int *)(a0 + 0x24) = iVar4;
      iVar4 = s1st_rand16();
      iVar3 = s1st_rand16();
      uVar1 = iVar4 % 4 + iVar3 % 4;
      iVar4 = (10 - ((int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1)) * 0x10000;
      *(int *)(a0 + 0x38) = iVar4;
      *(int *)(a0 + 0x34) = iVar4;
      *(undefined4 *)(a0 + 0x28) = 0;
      *(undefined4 *)(a0 + 0x2c) = 0;
      *(undefined4 *)(a0 + 0x30) = 0;
      pipe_r0 = ((s32 (*)())x005_obj_move_to)(a0,0,0xfff00000,0xc00000);
      a0 = pipe_r0;
    }
    iVar6 = iVar6 + 1;
    psVar5 = psVar5 + 1;
  } while (iVar6 < 0x10);
  return a0;
}

ORIG(0x06061594) void f_06061594(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  s1st_memcpy((int)((short *)((u8 *)pipe_frame + 0x0)),0x6061278,0x22);
  iVar4 = 0;
  do {
    sVar1 = *psVar3;
    psVar3 = psVar3 + 1;
    iVar2 = f_06062DE4((int)sVar1);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  s1st_task_remove(FN(0x0606133C));
  return;
}

ORIG(0x060619F4) void f_060619F4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  ushort uVar1;
  int iVar2;
  uint a1;
  int iVar3;
  int unaff_r10;
  int in_pr;
  
  iVar3 = 0;
  iVar2 = x006_light_get();
  do {
    uVar1 = *(ushort *)(iVar3 * 2 + *(int *)((*(volatile u32 *)0x06066A78) + 4));
    *(ushort *)(iVar2 + 0x26) = uVar1;
    a1 = (uint)uVar1;
    x006_gouraud_set((s16)((int)(short)iVar3),(u16)(a1));
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 2;
  } while (iVar3 < 0x20);
  x002_flag_set(0x111);
  x012_cost_fill(1,a1,param_3,param_4);
  x002_flag_clear(0x111);
  f_06061B08(0,0,0);
  return;
}

ORIG(0x06063168) int f_06063168(int param_1,int param_2,int param_3)
{
  int iVar1;
  int a0;
  word *pwVar2;
  int iVar3;
  undefined2 *puVar4;
  short *psVar5;
  
  pwVar2 = (word *)0x60b0000;
  iVar3 = 0;
  do {
    *pwVar2 = 0x4210;
    iVar3 = iVar3 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar3 < 0x10);
  iVar3 = s1st_vdp1_slot_find_free();
  iVar3 = s1st_vdp1_slot_alloc(iVar3,8,8,2,0x60b0000,-1);
  iVar1 = iVar3 + 0xda400000;
  if (iVar1 < 0) {
    iVar1 = iVar3 + -0x25bffff9;
  }
  s1st_decompress(param_3,0x60b0000);
  iVar3 = 0;
  psVar5 = &(*(volatile u16 *)0x060651F4);
  puVar4 = &(*(volatile u16 *)0x060651EE);
  do {
    a0 = s1st_vdp1_slot_find_free();
    s1st_vdp1_slot_alloc(a0,param_1,param_2,1,param_1 * param_2 * iVar3 * 2 + 0x60b0000,0);
    *puVar4 = (short)a0;
    *psVar5 = (short)(iVar1 >> 3) + (short)iVar3;
    psVar5 = psVar5 + 6;
    puVar4 = puVar4 + 6;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 4);
  iVar3 = x005_obj_alloc();
  if (iVar3 != 0) {
    *(dword *)(iVar3 + 0x18) = 0x100000;
    *(undefined1 *)(iVar3 + 0x5c) = 2;
    *(dword *)(iVar3 + 0x58) = 0x606521c;
    x005_obj_set_script(iVar3,0x606454c);
  }
  return iVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06061970 ((s32 (*)())FN(0x06061970))
void f_060609CC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x060609CC) void f_060609CC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a2;


  
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1e, 0x2);
  x012_ai_return_home(0x1e);
  iVar1 = 0;
  x012_e36(0x1e,0);
  x012_cost_fill(0x10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_unit_set_trigger_mask(0x1d,0x1e);
  x012_cell_taken(0x780000,0x48);
  x012_e19(0x1d,0x80);
  iVar1 = 4;
  x012_e36(0x1e,4);
  x012_unit_set_ai_mode(0x1e);
  x012_e19(0x1e,0x80);
  iVar1 = 0x1d;
  x012_unit_set_trigger_mask(0x1e,0x1d);
  x012_cost_fill(0x20);
  x012_e36(0x1d,2);
  a2 = 0x3f00000;
  x012_AI(0x1d,0x1f00000,0x3f00000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_e19(0x1d,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1e, 0x1);
  x012_ai_return_home(0x1e);
  x012_e19(0x1e,0x80);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_unit_set_trigger_mask(0x15,0x1d);
  x012_unit_set_trigger_mask(0x3d,0x1d);
  x012_e19(0x14,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_unit_set_trigger_mask(0x1d,0x14);
  iVar1 = 4;
  x012_e36(0x14,4);
  x012_unit_set_ai_mode(0x14);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_cost_fill(0x18);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_unit_set_trigger_mask(0x3d,0x1e);
  x012_e19(0x3d,0x80);
  iVar1 = 0x1e;
  x012_unit_set_trigger_mask(0x1d,0x1e);
  x012_cost_fill(0x10);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_cost_fill(0x20);
  f_06061970();
  x012_e19(0x3f,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())0x06014284)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define FUN_060703e4 ((s32 (*)())0x060703E4)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_0607042c ((s32 (*)())0x0607042C)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_06062E7C ((s32 (*)())FN(0x06062E7C))
#define f_06062F2C ((s32 (*)())FN(0x06062F2C))
#define f_0606334C ((s32 (*)())FN(0x0606334C))
#undef f_06061970
void f_0605E3E8(void);
void f_0605F128(void);
void f_06060B54(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_06060C70(undefined4 param_1,int param_2,int param_3,int param_4);
void f_06060F04(undefined4 param_1,int param_2,int param_3,int param_4);
void f_060615EC(void);
void f_06061970(void);
int f_06063284(int param_1);
void f_06063334(int param_1,undefined2 *param_2,undefined2 param_3);

ORIG(0x0605E3E8) void f_0605E3E8(void)
{
  /* funcdiff: --stub 06070000=0,0607018C=0,06070264=0,06070180=0,0607027C=0,060701A4=0,060702B8=0,060700E4=0,060701B0=0,060701EC=0,06070204=0,06070288=0,060702A0=0,06070168=0,0607036C=0,060701E0=0,060701BC=0,060701F8=0,06070210=0,06070414=0,0607042C=0,06070450=0,06070474=0,06070060=0,06070150=0x060E0000,06070084=0 --nargs 06070000=1,0607018C=3,06070264=2,06070180=1,0607027C=4,060701A4=3,060702B8=2,060700E4=2,060701B0=2,060701EC=2,06070204=2,06070288=0,060702A0=4,06070168=2,0607036C=1,060701E0=2,060701BC=1,060701F8=2,06070210=2,06070414=2,0607042C=1,06070450=3,06070474=2,06070060=1,06070150=1,06070084=2 --steps 2000000 */
  /* wait-loop cutscene: the engine exports it calls (waits, unit and object setters) are answered so the whole sequence runs and returns; their call arguments are still compared; unit_path_to answers a scratch address in RAM */
  s16 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  int iVar4;
  word *pwVar5;
  int *piVar6;
  undefined4 uVar7;
  int iVar8;
  dword dVar9;
  dword a2;
  int iVar10;
  dword dVar11;
  undefined4 *puVar12;
  int iVar13;
  int iVar14;
  
  pipe_frame[0] = 0x15;
  pipe_frame[1] = 0;
  pipe_frame[2] = 0x16;
  pipe_frame[3] = 0;
  pipe_frame[4] = 0x17;
  pipe_frame[5] = 0;
  pipe_frame[6] = 0x1d;
  pipe_frame[7] = 1;
  pipe_frame[8] = -1;
  x002_flag_set(0x846);
  x002_cutscene_begin();
  (*(code *)0x2431220)(0x4a8,0x210000);
  x005_sprite_register_sheet(0x210000);
  x002_flag_set(0x131);
  x012_range_from_cost((int)pipe_frame,0x268000);
  s1st_load_wait();
  x012_battle_deploy(0x6063db0);
  x012_ai_return_home_ex(0x2300000,-1,0xf00000,0);
  puVar3 = (*(s16 *volatile *)0x0603CA80);
  pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  puVar2 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x6aaa;
  *puVar2 = *puVar3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar13 = 0;
  f_0605E2AC();
  dVar9 = 0x6065230;
  iVar8 = (*(volatile u32 *)0x06066184);
  (*(volatile u32 *)0x06066180) = f_06063168(0x18,0x18, 0x6065230);
  s1st_task_add(FN(0x0605E168),0x100);
  s1st_task_add(FN(0x0605E1D0),0);
  *(undefined1 *)((*(volatile u32 *)0x06066180) + 0x5c) = 0;
  FUN_06070414((*(volatile u32 *)0x06066180),0x606454c);
  (*(volatile u32 *)0x06065EC4) = FUN_06070408(0x2198);
  *(undefined1 *)((*(volatile u32 *)0x06065EC4) + 0x5c) = 0;
  f_0606334C(0x18);
  do {
    iVar4 = x005_obj_alloc();
    piVar6 = (int *)(iVar13 * 4 + 0x6066190);
    *piVar6 = iVar4;
    if (iVar4 == 0) {
      dVar9 = 0x18;
      s1st_debug_print(0x605e3d0,0x18,0x18);
    }
    else {
      *(dword *)(iVar4 + 0x58) = 0x6065eb0;
      *(undefined1 *)(*piVar6 + 0x5d) = 0;
      *(undefined1 *)(*piVar6 + 0x5c) = 0;
      *(short *)(*piVar6 + 0x66) = (short)iVar13 * 8;
      *(word *)(*piVar6 + 6) = 0x4000;
      *(dword *)(*piVar6 + 0x1c) = 0x10000;
      *(dword *)(*piVar6 + 0x20) = 0x10000;
      *(dword *)(*piVar6 + 0x24) = 0x10000;
      x005_obj_set_script(*piVar6,0x6063d0c);
    }
    iVar13 = iVar13 + 1;
    iVar4 = 2;
  } while (iVar13 < 8);
  x012_e36(0x41,2);
  iVar13 = x012_unit_path_to(0x41);
  *(byte *)(iVar13 + 0x62) = *(byte *)(iVar13 + 0x62) | 2;
  iVar13 = x012_unit_path_to(0x41);
  *(byte *)(iVar13 + 0x5c) = *(byte *)(iVar13 + 0x5c) | 0x40;
  iVar13 = x012_unit_path_to(0x1e);
  *(undefined1 *)(iVar13 + 0x5c) = 0;
  s1st_sound_cmd(0x11);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x99d;
  iVar4 = 0x80;
  x012_e19(0x3f,0x80);
  FUN_06070474(0x1d,0);
  iVar13 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_e19(0x1d,0x80);
  x012_ai_follow_order(0x80000,0x10000);
  x012_ai_return_home_ex(0x2500000,0xffc00000,0x3500000,1);
  iVar10 = 0;
  iVar13 = 0x48;
  x012_occ_get(0,0xb40000, 0x48, 0x0);
  x012_occ_clear();
  x012_e19(0x15,0x80);
  x012_e19(0x1d,0x80);
  iVar8 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar8 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  x012_e19(0x14,0x80);
  iVar8 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  x012_e19(0x16,0x80);
  iVar8 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  x012_e19(0x3d,0x80);
  iVar8 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_e19(0x40,0x80);
  x012_e19(0x14,0x80);
  iVar8 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  iVar8 = iVar4;
  x012_e19(0x3f,0x80);
  x012_cost_fill(0x18);
  iVar8 = 1;
  x012_unit_has_held_triggers(0x41, 0x1);
  x012_ai_return_home(0x41);
  x012_e19(0x41,0x80);
  x012_cost_fill(0x18);
  iVar8 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_e19(0x40,0x80);
  x012_unit_set_trigger_mask(0x3f,0x40);
  iVar8 = 0x40;
  x012_unit_set_trigger_mask(0x3e,0x40);
  x012_cost_fill(0x18);
  iVar8 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_e19(0x40,0x80);
  x012_unit_set_trigger_mask(0x3f,0x41);
  iVar8 = 0x41;
  x012_unit_set_trigger_mask(0x3e,0x41);
  x012_cost_fill(0x20);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  x012_e19(0x3e,0x80);
  iVar8 = 0x3e;
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x3f,0x40);
  x012_e19(0x3f,0x80);
  iVar8 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_cost_fill(0x10);
  s1st_sound_cmd(0x22f);
  dVar9 = 0x6063b00;
  x012_path_dirs(0x40,0x6063b00);
  x012_cost_fill(0xc);
  dVar11 = 0x3800000;
  x012_ai_strategy_item(0x40,0x2400000,0x3800000);
  FUN_06070450((*(volatile u32 *)0x06065EC4),0x2400000,0x3800000);
  FUN_06070450((*(volatile u32 *)0x06066180),0x2400000,0x3800000);
  iVar8 = (*(volatile u32 *)0x06066180);
  dVar9 = 0x6063878;
  *(dword *)((*(volatile u32 *)0x06066180) + 0x10) = 0xffbc0000;
  *(dword *)(iVar8 + 0x40) = 0xffbc0000;
  FUN_06070414((*(volatile u32 *)0x06065EC4), 0x6063878);
  x012_cost_fill(0x18);
  s1st_sound_cmd(0x22d);
  dVar9 = 0x6064cac;
  x012_path_dirs(0x40,0x6064cac);
  iVar8 = x012_unit_path_to(0x40);
  *(undefined1 *)(iVar8 + 0x5c) = 1;
  x012_ai_return_home(0x40);
  x012_unit_set_trigger_mask(0x3e,0x40);
  iVar8 = 0x40;
  x012_unit_set_trigger_mask(0x3f,0x40);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x40,0x41);
  x012_e19(0x40,0x80);
  x012_e19(0x1d,0x80);
  iVar8 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  s1st_sound_cmd(6);
  iVar13 = 3;
  x012_e36(0x41,3);
  x012_cost_fill(0x4f);
  iVar8 = x012_unit_path_to(0x41);
  *(byte *)(iVar8 + 0x5c) = *(byte *)(iVar8 + 0x5c) & 0xbf;
  x012_cost_fill(0x3c);
  iVar14 = 0;
  f_06061970();
  x012_cost_fill(0x1e);
  FUN_06070414((*(volatile u32 *)0x06066180),0x6063a04);
  FUN_06070414((*(volatile u32 *)0x06065EC4),0x6063934);
  iVar13 = 1;
  x012_e41(0x40, 0x1);
  iVar8 = x012_unit_path_to(0x40);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 2;
  iVar8 = x012_unit_path_to(0x40);
  dVar9 = 0x6063ce4;
  *(byte *)(iVar8 + 0x5c) = *(byte *)(iVar8 + 0x5c) | 0x40;
  x012_path_dirs(0x40,0x6063ce4);
  x012_cost_fill(1);
  dVar9 = 0x6063bc4;
  x012_path_dirs(0x40,0x6063bc4);
  x012_cost_fill(0x60);
  iVar8 = x012_unit_path_to(0x41);
  *(byte *)(iVar8 + 0x62) = *(byte *)(iVar8 + 0x62) | 2;
  iVar8 = x012_unit_path_to(0x41);
  iVar4 = 7;
  iVar13 = 2;
  piVar6 = (int *)0x6066190;
  *(byte *)(iVar8 + 0x5c) = *(byte *)(iVar8 + 0x5c) | 0x40;
  do {
    iVar8 = *piVar6;
    piVar6 = piVar6 + 1;
    iVar14 = iVar14 + 1;
    *(undefined1 *)(iVar8 + 0x5c) = 2;
  } while (iVar14 < 8);
  x012_cost_fill(0x20);
  iVar10 = 0;
  s1st_task_add(FN(0x0605E21C),0x100);
  dVar9 = 0x6063cb8;
  x012_path_dirs(0x41,0x6063cb8);
  x012_cost_fill(1);
  dVar9 = 0x6063c74;
  x012_path_dirs(0x41,0x6063c74);
  iVar8 = x012_unit_path_to(0x41);
  *(undefined1 *)(iVar8 + 0x5d) = 0;
  do {
    *(int *)(iVar8 + 0x54) = *(int *)(iVar8 + 0x54) + -0x8000;
    x012_cost_fill(1);
    iVar10 = iVar10 + 1;
    dVar9 = 0x40;
  } while (iVar10 < 0x40);
  x012_unit_set_trigger_mask(0x41,0x40);
  x012_e19(0x40,0x80);
  iVar10 = 0;
  puVar12 = (undefined4 *)0x6066190;
  do {
    uVar7 = *puVar12;
    puVar12 = puVar12 + 1;
    FUN_06070414(uVar7,0x6063d68);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 8);
  (*(volatile s8 *)0x06066152) = 0xc;
  (*(volatile u16 *)0x060661F0) = 0x16c1;
  dVar9 = 0x6063c94;
  x012_path_dirs(0x41,0x6063c94);
  *(undefined1 *)(iVar8 + 0x5d) = 0;
  iVar10 = 0;
  do {
    *(int *)(iVar8 + 0x54) = *(int *)(iVar8 + 0x54) - 0x20000;
    x012_cost_fill(1);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 0x20);
  x012_cost_fill(0x20);
  *(undefined4 *)(iVar8 + 0x70) = 0;
  iVar10 = 0;
  *(undefined4 *)(iVar8 + 0x10) = *(undefined4 *)(iVar8 + 0x54);
  *(undefined1 *)(iVar8 + 0x5d) = 0;
  do {
    *(dword *)(iVar8 + 0x10) = *(int *)(iVar8 + 0x10) + 0x10000;
    x012_cost_fill(1);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 0x60);
  *(undefined1 *)(iVar8 + 0x5d) = 3;
  dVar9 = 0x606454c;
  x012_path_dirs(0x41,0x606454c);
  x012_cost_fill(1);
  iVar10 = 0;
  do {
    sVar1 = *(short *)(iVar8 + 8);
    if (sVar1 == 0) break;
    *(short *)(iVar8 + 8) = sVar1 + 0x1000;
    x012_cost_fill(1);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 0x10);
  iVar8 = x012_unit_path_to(0x41);
  *(undefined4 *)(iVar8 + 0x70) = 0;
  (*(volatile s8 *)0x06066152) = 8;
  (*(volatile u16 *)0x060661F0) = 0xb60;
  iVar8 = x012_unit_path_to(0x41);
  *(undefined1 *)(iVar8 + 0x5c) = 0;
  iVar8 = x012_unit_path_to(0x1e);
  *(undefined1 *)(iVar8 + 0x5c) = 1;
  x012_cost_fill(0x20);
  iVar8 = -0x8000;
  x012_unit_slot_param(0x1e, -0x8000);
  x012_cost_fill(0x1e);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  *(undefined4 *)((*(s16 *volatile *)0x0603CA80) + 8) = 0x20;
  *(dword *)(puVar2 + 2) = 0xfe400000;
  x012_ai_follow_order(0x10000,0x8000);
  dVar11 = 0x2400000;
  x012_ai_return_home_ex(0x2400000,0xffe00000,0x3100000,1);
  dVar9 = 0x80000;
  iVar4 = 0;
  iVar13 = 0x60;
  x012_occ_get(0xa0000,0x80000, 0x60, 0x0);
  iVar8 = x012_unit_path_to(0x1e);
  *(dword *)(iVar8 + 0x38) = 0x18000;
  iVar8 = x012_unit_path_to(0x1e);
  *(dword *)(iVar8 + 0x34) = 0x18000;
  x012_e36(0x1e,2);
  dVar9 = 0x2d00000;
  x012_AI(0x1e,0x2400000,0x2d00000);
  x012_cost_fill(0x78);
  iVar8 = 1;
  x012_e36(0x1e,1);
  x012_cost_fill(0x20);
  iVar8 = 3;
  x012_e36(0x1e,3);
  x012_unit_set_ai_mode(0x1e);
  x012_cost_fill(0x10);
  (*(volatile s8 *)0x06066152) = '\x0f';
  (*(volatile u16 *)0x06066150) = 0xc000;
  (*(volatile u16 *)0x060661F0) = 0x580;
  x012_cost_fill(0x10);
  (*(volatile u16 *)0x060661F0) = 0;
  x012_cost_fill(0x10);
  x012_e19(0x1e,0x80);
  x012_ai_return_home_ex(0x2500000,0xffc00000,0x3500000,1);
  dVar9 = 0xfff80000;
  iVar13 = 0;
  iVar8 = 0x40;
  x012_occ_get(0xfff80000,0xfff80000, 0x40, 0x0);
  iVar4 = 0;
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  (*(volatile u16 *)0x060661F0) = 0x2d8;
  do {
    (*(volatile s8 *)0x06066152) = (*(volatile s8 *)0x06066152) + -1;
    x012_cost_fill(4);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0xf);
  s1st_task_remove(FN(0x0605E21C));
  dVar9 = 0x6063c10;
  x012_path_dirs(0x40,0x6063c10);
  x012_cost_fill(0x40);
  iVar4 = x012_unit_path_to(0x40);
  *(byte *)(iVar4 + 0x5c) = *(byte *)(iVar4 + 0x5c) & 0xbf;
  x012_e41(0x40, 0x0);
  FUN_06070414((*(volatile u32 *)0x06066180),0x6063abc);
  dVar9 = 0x60639d0;
  FUN_06070414((*(volatile u32 *)0x06065EC4), 0x60639d0);
  FUN_0607042c((*(volatile u32 *)0x06066180));
  x012_cost_fill(0x18);
  x012_unit_slot_param(0x40, -0x8000);
  x012_e19(0x40,0x80);
  iVar4 = 0;
  s1st_sound_cmd(0x22f);
  dVar9 = 0x6063b00;
  x012_path_dirs(0x40,0x6063b00);
  x012_ai_return_home(0x40);
  dVar9 = 0x2400000;
  x012_ai_strategy_item(0x40,0x2400000,0x3d00000);
  s1st_sound_cmd(0xf0);
  x012_tile_is_free(3);
  iVar8 = 7;
  pwVar5 = (word *)0x6066160;
  do {
    *pwVar5 = 0x4210;
    iVar4 = iVar4 + 1;
    pwVar5 = pwVar5 + 1;
  } while (iVar4 < 8);
  ((s32 (*)())f_060619F4)();
  a2 = 0x3d00000;
  FUN_06070450((*(volatile u32 *)0x06065EC4),0x2400000, 0x3d00000);
  dVar9 = 0x6063878;
  FUN_06070414((*(volatile u32 *)0x06065EC4), 0x6063878);
  x012_cost_fill(0x18);
  s1st_sound_cmd(0x11);
  s1st_sound_cmd(0x22d);
  dVar9 = 0x6064cac;
  x012_path_dirs(0x40,0x6064cac);
  iVar13 = x012_unit_path_to(0x40);
  *(undefined1 *)(iVar13 + 0x5c) = 1;
  x012_ai_return_home(0x40);
  x012_unit_slot_param(0x40, 0x0);
  iVar13 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_cost_fill(0x10);
  iVar13 = -0x8000;
  x012_unit_slot_param(0x40, -0x8000);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  iVar13 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar13 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_e19(0x3f,0x80);
  iVar13 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  x012_unit_has_held_triggers(0x3f, 0x1);
  iVar13 = 0x14;
  x012_unit_set_trigger_mask(0x3f,0x14);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar13 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  x012_unit_set_trigger_mask(0x3f,0x14);
  x012_unit_set_trigger_mask(0x3e,0x14);
  iVar13 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  s1st_sound_cmd(0x22f);
  dVar11 = 0x6063b00;
  dVar9 = dVar11;
  x012_path_dirs(0x3e,0x6063b00);
  x012_cost_fill(0x18);
  x012_path_dirs(0x3f,0x6063b00);
  x012_cost_fill(0x18);
  s1st_sound_cmd(0xf0);
  x012_ai_follow_order(0x80000,0x40000);
  dVar9 = 0xf00000;
  iVar13 = 1;
  x012_ai_return_home_ex(0x2300000,0,0xf00000,1);
  x012_cell_taken(0xff6a0000,0x48);
  x012_occ_clear();
  x002_play_scene_music();
  x012_monster(0x16,0x17);
  x012_e19(0x17,0x80);
  iVar8 = 1;
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_ai_return_home(0x16);
  x012_unit_slot_param(0x16, 0x0);
  x012_e19(0x16,0x80);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80);
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_e19(0x1d,0x80);
  x012_monster(0x14,0x15);
  x012_e36(0x15,3);
  iVar8 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_e36(0x15,1);
  x012_unit_slot_param(0x14, 0x0);
  x012_unit_slot_param(0x15, 0x0);
  x012_e19(0x15,0x80);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605F128) void f_0605F128(void)
{
  /* funcdiff: --stub 06070000=0,0607018C=0,06070264=0,06070180=0,0607027C=0,060701A4=0,060702B8=0,060700E4=0,060701B0=0,060701EC=0,06070204=0,06070288=0,060702A0=0,06070168=0,0607036C=0,060701E0=0,060701BC=0,060701F8=0,06070210=0,06070414=0,0607042C=0,06070450=0,06070474=0,0607021C=0,060703E4=0,06070174=0,06070354=0,060702AC=0,0607015C=0,06070198=0,06070060=0,06070150=0x060E0000,06070084=0 --nargs 06070000=1,0607018C=3,06070264=2,06070180=1,0607027C=4,060701A4=3,060702B8=2,060700E4=2,060701B0=2,060701EC=2,06070204=2,06070288=0,060702A0=4,06070168=2,0607036C=1,060701E0=1,060701BC=1,060701F8=2,06070210=2,06070414=2,0607042C=1,06070450=3,06070474=2,0607021C=1,060703E4=3,06070174=1,06070354=3,060702AC=0,0607015C=3,06070198=1,06070060=1,06070150=1,06070084=2 --steps 2000000 */
  /* wait-loop cutscene: the engine exports it calls (waits, unit and object setters) are answered so the whole sequence runs and returns; their call arguments are still compared; unit_path_to answers a scratch address in RAM */
  s16 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  code *pcVar7;
  uint uVar8;
  dword dVar9;
  dword dVar10;
  int iVar11;
  word *pwVar12;
  dword dVar13;
  dword a2;
  uint uVar14;
  int iVar15;
  dword a1;
  int iVar16;
  int a4;
  int a5;
  int a7;
  
  pipe_frame[0] = 21;
  pipe_frame[1] = 0;
  pipe_frame[2] = 22;
  pipe_frame[3] = 1;
  pipe_frame[4] = 23;
  pipe_frame[5] = 0;
  pipe_frame[6] = 29;
  pipe_frame[7] = 1;
  pipe_frame[8] = -1;
  pipe_frame[10] = 21;
  pipe_frame[11] = 0;
  pipe_frame[12] = 22;
  pipe_frame[13] = 1;
  pipe_frame[14] = 23;
  pipe_frame[15] = 1;
  pipe_frame[16] = 29;
  pipe_frame[17] = 1;
  pipe_frame[18] = -1;
  x002_cutscene_begin();
  *(volatile int *)&pipe_frame[20] = 0;
  iVar4 = x002_flag_test(0x847);
  if (iVar4 == 0) {
    *(volatile int *)&pipe_frame[20] = 1;
  }
  (*(code *)0x2431220)(0x4a9,0x210000);
  x005_sprite_register_sheet(0x210000);
  x002_flag_set(0x131);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_range_from_cost((int)pipe_frame,0x25c000);
  }
  else {
    x012_range_from_cost((int)&pipe_frame[10],0x24c000);
    (*(volatile u16 *)0x0606417C) = 199;
  }
  x012_battle_deploy(0x606408c);
  x012_ai_return_home_ex(0x2500000,-1,0x3f00000,0);
  puVar3 = (*(s16 *volatile *)0x0603CA80);
  pwVar12 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar12 = 0;
  puVar2 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar12 = 0x9556;
  *puVar2 = *puVar3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  ((s32 (*)())f_0605F050)(0x603ca80);
  dVar10 = 0x6065230;
  iVar4 = (*(volatile u32 *)0x06066184);
  (*(volatile u32 *)0x06066180) = f_06063168(0x18,0x18, 0x6065230);
  s1st_task_add(FN(0x0605E168),0x100);
  s1st_task_add(FN(0x0605E1D0),0);
  dVar9 = 0x606454c;
  *(undefined1 *)((*(volatile u32 *)0x06066180) + 0x5c) = 0;
  FUN_06070414((*(volatile u32 *)0x06066180), 0x606454c);
  (*(volatile u32 *)0x06065EC8) = FUN_06070408(0x2198);
  *(undefined1 *)((*(volatile u32 *)0x06065EC8) + 0x5c) = 0;
  iVar5 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar5 + 0x5c) = 0;
  iVar5 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar5 + 0x5c) = 0;
  iVar5 = x012_unit_path_to(0x41);
  *(undefined1 *)(iVar5 + 0x5c) = 0;
  x012_e36(0x1e,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9c8;
  iVar5 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_e19(0x40,0x80);
  iVar5 = 2;
  x012_unit_has_held_triggers(0x17, 0x2);
  x012_ai_return_home(0x17);
  x012_e19(0x17,0x80);
  iVar5 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_e19(0x40,0x80);
  iVar5 = 4;
  x012_e36(0x16,4);
  x012_unit_set_ai_mode(0x16);
  x012_e19(0x16,0x80);
  iVar5 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40);
  x012_cost_fill(0x10);
  dVar9 = 0x6065050;
  x012_path_dirs(0x40,0x6065050);
  x012_cost_fill(0x10);
  x012_ai_move_and_act(0x40);
  x012_cost_fill(0x60);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    pcVar7 = (code *)FN(0x060609CC);
  }
  else {
    pcVar7 = (code *)FN(0x06060B54);
  }
  (*pcVar7)();
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023B04) = 0x9d4;
  dVar9 = 0x60637b0;
  x012_path_dirs(0x14,0x60637b0);
  x012_path_dirs(0x15,0x60637b0);
  x012_path_dirs(0x3d,0x60637b0);
  x012_path_dirs(0x16,0x60637b0);
  x012_path_dirs(0x17,0x60637b0);
  x012_path_dirs(0x1d,0x60637b0);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_path_dirs(0x1e,0x60637b0);
  }
  x012_cost_fill(0x5a);
  x012_path_dirs(0x14,0x606454c);
  x012_path_dirs(0x15,0x606454c);
  x012_path_dirs(0x3d,0x606454c);
  x012_path_dirs(0x16,0x606454c);
  x012_path_dirs(0x17,0x606454c);
  x012_path_dirs(0x1d,0x606454c);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_path_dirs(0x1e,0x606454c);
  }
  iVar16 = 0x80;
  x012_e19(0x1d,0x80);
  s1st_sound_cmd(0x11);
  dVar10 = 0x4100000;
  FUN_06070450((*(volatile u32 *)0x06065EC8),0x2500000, 0x4100000);
  dVar9 = 0x6063f6c;
  *(word *)((*(volatile u32 *)0x06065EC8) + 6) = 0x2198;
  FUN_06070414((*(volatile u32 *)0x06065EC8),0x6063f6c);
  x012_cost_fill(0x18);
  x012_cell_taken(0x1e0000,0x80);
  iVar6 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  iVar6 = x012_unit_path_to(0x3f);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 2;
  iVar6 = x012_unit_path_to(0x3f);
  *(byte *)(iVar6 + 0x5c) = *(byte *)(iVar6 + 0x5c) | 0x40;
  x012_path_dirs(0x3f,0x6063efc);
  x012_unit_set_trigger_mask(0x14,0x3f);
  x012_unit_set_trigger_mask(0x15,0x3f);
  x012_unit_set_trigger_mask(0x3d,0x3f);
  x012_unit_set_trigger_mask(0x16,0x3f);
  x012_unit_set_trigger_mask(0x17,0x3f);
  x012_unit_set_trigger_mask(0x1d,0x3f);
  dVar9 = 0x3f;
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_unit_set_trigger_mask(0x1e,0x3f);
  }
  x012_cost_fill(0x40);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    iVar6 = x012_unit_path_to(0x1e);
    *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
    x012_e36(0x1e,2);
    dVar10 = 0x3f00000;
    dVar9 = 0x1b00000;
    x012_AI(0x1e,0x1b00000,0x3f00000);
    x012_cost_fill(8);
  }
  iVar6 = x012_unit_path_to(0x1d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x1d,2);
  dVar9 = 0x3f00000;
  x012_AI(0x1d,0x1d00000,0x3f00000);
  x012_unit_slot_flags(0x1d);
  iVar6 = 1;
  x012_e36(0x1d,1);
  x012_cost_fill(1);
  iVar6 = x012_unit_path_to(0x1d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  iVar6 = 1;
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_e36(0x1e,1);
    iVar16 = x012_unit_path_to(0x1e);
    *(byte *)(iVar16 + 0x62) = *(byte *)(iVar16 + 0x62) | 1;
  }
  iVar6 = x012_unit_path_to(0x3d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x3d,2);
  dVar13 = 0x3b00000;
  dVar10 = 0x2700000;
  dVar9 = dVar13;
  x012_AI(0x3d,0x2700000,0x3b00000);
  x012_cost_fill(4);
  iVar6 = x012_unit_path_to(0x15);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x15,2);
  dVar9 = 0x2300000;
  x012_AI(0x15,0x2300000,0x3b00000);
  x012_cost_fill(4);
  iVar6 = x012_unit_path_to(0x14);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x14,2);
  dVar9 = 0x3c00000;
  x012_AI(0x14,0x2500000,0x3c00000);
  x012_unit_slot_flags(0x14);
  iVar16 = 1;
  x012_e36(0x14,1);
  x012_cost_fill(1);
  iVar6 = x012_unit_path_to(0x14);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  iVar6 = x012_unit_path_to(0x3d);
  iVar16 = 1;
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x012_e36(0x3d,1);
  iVar6 = x012_unit_path_to(0x15);
  iVar16 = 1;
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x012_e36(0x15,1);
  iVar6 = x012_unit_path_to(0x16);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x16,2);
  dVar13 = 0x3900000;
  dVar10 = 0x2600000;
  dVar9 = dVar13;
  x012_AI(0x16,0x2600000,0x3900000);
  x012_cost_fill(4);
  iVar6 = x012_unit_path_to(0x17);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x17,2);
  x012_AI(0x17,0x2400000,0x3900000);
  x012_unit_slot_flags(0x17);
  iVar16 = 1;
  x012_e36(0x17,1);
  x012_cost_fill(1);
  iVar6 = x012_unit_path_to(0x17);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  iVar6 = x012_unit_path_to(0x16);
  iVar16 = 1;
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x012_e36(0x16,1);
  x012_ai_return_home(0x3f);
  dVar9 = 0x6064004;
  FUN_06070414((*(volatile u32 *)0x06065EC8), 0x6064004);
  x012_cost_fill(0x20);
  iVar6 = x012_unit_path_to(0x3f);
  *(byte *)(iVar6 + 0x5c) = *(byte *)(iVar6 + 0x5c) & 0xbf;
  x012_cost_fill(0x10);
  iVar6 = -0x6000;
  x012_unit_slot_param(0x3f, -0x6000);
  x012_cost_fill(0x18);
  iVar6 = 0x6000;
  x012_unit_slot_param(0x3f, 0x6000);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x3f,0x14);
  iVar6 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  x012_e19(0x15,0x80);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  iVar6 = 0x14;
  x012_monster(0x15,0x14);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x3f);
  x012_unit_set_trigger_mask(0x15,0x3f);
  x012_e19(0x14,0x80);
  iVar6 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  x012_monster(0x14,0x15);
  x012_monster(0x16,0x17);
  iVar6 = 0x1e;
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_monster(0x1d,0x1e);
  }
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x3f);
  x012_unit_set_trigger_mask(0x15,0x3f);
  x012_unit_set_trigger_mask(0x3d,0x3f);
  x012_unit_set_trigger_mask(0x16,0x3f);
  x012_unit_set_trigger_mask(0x17,0x3f);
  x012_unit_set_trigger_mask(0x1d,0x3f);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_unit_set_trigger_mask(0x1e,0x3f);
  }
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_unit_has_held_triggers(0x17, 0x1);
  x012_unit_has_held_triggers(0x1d, 0x1);
  iVar6 = 1;
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_unit_has_held_triggers(0x1e, 0x1);
  }
  x012_cost_fill(0x18);
  iVar6 = 0;
  x002_flag_set(0x111);
  do {
    x006_light_tint(-1,-1,0);
    iVar16 = (int)(char)(-0xd - (char)iVar6);
    iVar11 = -0xd;
    f_06061B08((s8)((int)(char)(-0x10 - (char)iVar6)));
    x012_cost_fill(1);
    iVar6 = iVar6 + 1;
    iVar11 = 0;
  } while (iVar6 < 3);
  x002_flag_clear(0x111);
  x012_cost_fill(0x18);
  dVar9 = 0x60637b0;
  x012_path_dirs(0x14,0x60637b0);
  x012_path_dirs(0x15,0x60637b0);
  x012_path_dirs(0x3d,0x60637b0);
  x012_path_dirs(0x16,0x60637b0);
  x012_path_dirs(0x17,0x60637b0);
  x012_path_dirs(0x1d,0x60637b0);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_path_dirs(0x1e,0x60637b0);
  }
  x012_cost_fill(0x50);
  x012_path_dirs(0x14,0x606454c);
  x012_path_dirs(0x15,0x606454c);
  x012_path_dirs(0x3d,0x606454c);
  x012_path_dirs(0x16,0x606454c);
  x012_path_dirs(0x17,0x606454c);
  x012_path_dirs(0x1d,0x606454c);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_path_dirs(0x1e,0x606454c);
  }
  x012_e19(0x3e,0x80);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  x012_e19(0x3e,0x80);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  iVar6 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  x012_e19(0x3e,0x80);
  s1st_sound_cmd(0x29);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0xfc);
  s1st_sound_cmd(0xfd);
  x012_unit_has_held_triggers(0x17, 0x1);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_cost_fill(0x18);
  dVar10 = 0x6064858;
  dVar9 = 0x1003e;
  FUN_060703e4(0x16,0x1003e,0x6064858);
  FUN_060703e4(0x17,0x1003e,0x6064858);
  iVar6 = x012_unit_path_to(0x16);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x16,2);
  dVar13 = 0x3900000;
  dVar10 = 0x2700000;
  dVar9 = dVar13;
  x012_AI(0x16,0x2700000,0x3900000);
  iVar6 = x012_unit_path_to(0x17);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x17,2);
  x012_AI(0x17,0x2200000,0x3900000);
  x012_unit_slot_flags(0x17);
  iVar6 = 1;
  x012_e36(0x17,1);
  x012_cost_fill(1);
  iVar6 = x012_unit_path_to(0x17);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x012_e36(0x16,1);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  iVar6 = 0x3e;
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_cost_fill(0x18);
  x012_cell_taken(0xff6a0000,0x40);
  FUN_060703e4(0x14,0x1003e,0x6064858);
  FUN_060703e4(0x15,0x1003e,0x6064858);
  FUN_060703e4(0x3d,0x1003e,0x6064858);
  iVar6 = 0x1d;
  FUN_060703e4(0x1d,0x1003e,0x6064858);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    iVar6 = 0x1e;
    FUN_060703e4(0x1e,0x1003e,0x6064858);
  }
  x012_unit_is_boss();
  a2 = 0x10000;
  a1 = 0x20000;
  dVar9 = a1;
  dVar10 = a2;
  x012_unit_path_to_partial(0x14,0x20000,0x10000);
  iVar6 = x012_unit_path_to(0x14);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x14,2);
  dVar10 = 0x3d00000;
  dVar13 = 0x2100000;
  dVar9 = dVar13;
  x012_AI(0x14,0x2100000,0x3d00000);
  x012_cost_fill(8);
  dVar9 = a1;
  dVar10 = a2;
  x012_unit_path_to_partial(0x15,0x20000,0x10000);
  iVar6 = x012_unit_path_to(0x15);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x15,2);
  dVar10 = 0x3b00000;
  dVar9 = dVar10;
  x012_AI(0x15,0x2100000,0x3b00000);
  x012_cost_fill(8);
  x012_unit_path_to_partial(0x3d,0x20000,0x10000);
  iVar6 = x012_unit_path_to(0x3d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) & 0xfe;
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2900000,0x3b00000);
  x012_unit_slot_flags(0x3d);
  iVar16 = 1;
  x012_e36(0x3d,1);
  x012_cost_fill(1);
  iVar6 = x012_unit_path_to(0x3d);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x012_cost_fill(0x10);
  x012_e36(0x14,1);
  iVar16 = 1;
  x012_e36(0x15,1);
  iVar6 = x012_unit_path_to(0x14);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  iVar6 = x012_unit_path_to(0x15);
  *(byte *)(iVar6 + 0x62) = *(byte *)(iVar6 + 0x62) | 1;
  x012_unit_path_to_partial(0x14,0x40000,0x20000);
  dVar10 = 0x3700000;
  FUN_06070450((*(volatile u32 *)0x06065EC8),0x2400000, 0x3700000);
  dVar9 = 0x6063f6c;
  *(word *)((*(volatile u32 *)0x06065EC8) + 6) = 0x6188;
  uVar14 = 0;
  FUN_06070414((*(volatile u32 *)0x06065EC8),0x6063f6c);
  x012_cost_fill(0x18);
  iVar6 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  dVar9 = 0x6063f48;
  x012_path_dirs(0x3e,0x6063f48);
  x012_cost_fill(0x10);
  do {
    uVar8 = uVar14 & 0x1f;
    (*(volatile u16 *)0x06066160) = (ushort)(uVar8 << 10) | (ushort)(uVar8 << 5) | (ushort)uVar8;
    (*(volatile u16 *)0x06066162) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066164) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066166) = (*(volatile u16 *)0x06066160);
    x012_cost_fill(1);
    uVar14 = uVar14 + 1;
  } while ((int)uVar14 < 0x10);
  (*(volatile u32 *)0x06023AF4) = 0x18;
  iVar16 = 0x20;
  iVar6 = -0x40;
  x012_unit_clear_status(-0x40, -0x40, 0x20);
  uVar14 = 0;
  do {
    (*(volatile u16 *)0x06066160) =
         (ushort)((uVar14 + 0x10 & 0x1f) << 10) |
         (ushort)((((int)(((uVar14 & 0x80000000) != 0) + uVar14) >> 1) + 0x10U & 0x1f) << 5) | 0x10;
    (*(volatile u16 *)0x06066162) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066164) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066166) = (*(volatile u16 *)0x06066160);
    x012_cost_fill(1);
    uVar14 = uVar14 + 1;
  } while ((int)uVar14 < 0x10);
  x012_cost_fill(8);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  iVar16 = 0;
  iVar6 = 0;
  x012_unit_clear_status(0, 0x0, 0x0);
  uVar14 = 0;
  do {
    (*(volatile u16 *)0x06066160) =
         (ushort)((0x1f - uVar14 & 0x1f) << 10) |
         (ushort)((0x17U - ((int)(((uVar14 & 0x80000000) != 0) + uVar14) >> 1) & 0x1f) << 5) | 0x10;
    (*(volatile u16 *)0x06066162) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066164) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066166) = (*(volatile u16 *)0x06066160);
    x012_cost_fill(1);
    uVar14 = uVar14 + 1;
  } while ((int)uVar14 < 0x10);
  FUN_06070414((*(volatile u32 *)0x06065EC8),0x6064004);
  iVar6 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  iVar6 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar6 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  iVar6 = 1;
  x012_e41(0x3f, 0x1);
  x012_cost_fill(0x18);
  iVar6 = 6;
  x012_e36(0x3f,6);
  x012_cost_fill(0x32);
  dVar10 = 0x4100000;
  FUN_06070450((*(volatile u32 *)0x06066180),0x2500000, 0x4100000);
  dVar9 = 0x6063a04;
  FUN_06070414((*(volatile u32 *)0x06066180),0x6063a04);
  iVar6 = (*(volatile u32 *)0x06066180);
  *(dword *)((*(volatile u32 *)0x06066180) + 0x10) = 0xffbc0000;
  *(dword *)(iVar6 + 0x40) = 0xffbc0000;
  FUN_06070414((*(volatile u32 *)0x06066180),0x6063a04);
  s1st_sound_cmd(0x213);
  x012_cost_fill(0x20);
  (*(volatile u32 *)0x06023AF4) = 8;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),8);
  s1st_fade_wait();
  f_0606129C();
  f_06061108();
  s1st_task_add(FN(0x0606114C),0x100);
  iVar6 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x21b);
  x012_cost_fill(0x1e);
  dVar9 = 0xfff00000;
  iVar11 = 0;
  iVar6 = 0x60;
  x012_occ_get(0x80000,0xfff00000, 0x60, 0x0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  *(undefined4 *)((*(s16 *volatile *)0x0603CA80) + 8) = 0x20;
  *(dword *)(puVar2 + 2) = 0xfe800000;
  x012_cost_fill(0x32);
  iVar4 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  iVar4 = x012_unit_path_to(0x41);
  *(undefined1 *)(iVar4 + 0x5c) = 1;
  (*(volatile u16 *)0x06066168) = 0x5294;
  (*(volatile u16 *)0x0606616C) = 0x5294;
  iVar4 = 0;
  x012_e36(0x41,0);
  x012_cost_fill(0x32);
  (*(volatile u16 *)0x06066168) = 0x6318;
  (*(volatile u16 *)0x0606616C) = 0x6318;
  iVar4 = 1;
  x012_e36(0x41,1);
  x012_cost_fill(0x32);
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u16 *)0x06066168) = 0x4210;
  (*(volatile u16 *)0x0606616C) = 0x4210;
  x012_e36(0x41,2);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x25a);
  s1st_task_remove(FN(0x0606114C));
  f_06061228();
  f_06061594();
  (*(volatile u32 *)0x06023AF4) = 0x40;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x40);
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  FUN_06070414((*(volatile u32 *)0x06066180),0x6063abc);
  x012_e41(0x3f, 0x0);
  iVar4 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  iVar4 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(0x40);
  x012_e36(0x41,3);
  dVar10 = 0x6064050;
  dVar9 = dVar10;
  FUN_06070414((*(volatile u32 *)0x06065EC8), 0x6064050);
  ((s32 (*)())f_0605F0E4)();
  x012_cost_fill(0x10);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_cost_fill(0x18);
  x012_e36(0x41,4);
  dVar9 = dVar10;
  FUN_06070414((*(volatile u32 *)0x06065EC8),0x6064050);
  ((s32 (*)())f_0605F0E4)();
  x012_cost_fill(0x10);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_cost_fill(0x18);
  x012_e36(0x41,5);
  FUN_06070414((*(volatile u32 *)0x06065EC8),0x6064050);
  ((s32 (*)())f_0605F0E4)();
  x012_cost_fill(0x10);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_cost_fill(0x18);
  FUN_06070414((*(volatile u32 *)0x06065EC8),0x6064050);
  s1st_sound_cmd(0x261);
  f_060615EC();
  iVar16 = 0xa4;
  iVar4 = iVar16;
  x012_unit_clear_status(0xa4, 0xa4, 0xa4);
  x012_cost_fill(8);
  iVar6 = x012_unit_path_to(0x41);
  *(undefined1 *)(iVar6 + 0x5c) = 0;
  iVar6 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar6 + 0x5c) = 1;
  x012_cost_fill(0x28);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  dVar9 = 0x100000;
  iVar16 = 0;
  iVar6 = 0x40;
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x012_occ_get(0xfff80000,0x100000, 0x40, 0x0);
  x012_cost_fill(0x38);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar4 = 0x80;
  x012_e19(0x3e,0x80);
  iVar4 = x012_unit_path_to(0x3f);
  *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar9 = 0x4300000;
  x012_AI(0x3f,0x2500000,0x4300000);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1);
  iVar4 = x012_unit_path_to(0x3f);
  *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) | 1;
  x012_e19(0x3f,0x80);
  iVar4 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  iVar4 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  x012_unit_path_to_partial(0x3e,0x20000,0x10000);
  x012_e36(0x3e,2);
  dVar9 = 0x3900000;
  x012_AI(0x3e,0x2500000,0x3900000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_unit_set_trigger_mask(0x3e,0x3f);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3e,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  iVar4 = x012_unit_path_to(0x3f);
  *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) & 0xfe;
  x012_e36(0x3f,2);
  dVar9 = 0x4500000;
  x012_AI(0x3f,0x2500000,0x4500000);
  x012_unit_slot_flags(0x3f);
  iVar4 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(1);
  iVar4 = x012_unit_path_to(0x3f);
  *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) | 1;
  x012_e36(0x3e,2);
  dVar10 = 0x3b00000;
  x012_AI(0x3e,0x2500000,0x3b00000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_e19(0x3e,0x80);
  iVar4 = 4;
  x012_e36(0x3f,4);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  iVar4 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  x012_e19(0x3e,0x80);
  iVar4 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_ai_return_home(0x3f);
  iVar4 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x3f,0x1d);
  x012_e19(0x3f,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_unit_set_trigger_mask(0x1d,0x3f);
  iVar4 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_e19(0x3f,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(0x18);
  s1st_sound_cmd(0x22f);
  dVar9 = 0x6063b00;
  x012_path_dirs(0x3f,0x6063b00);
  x012_cost_fill(0x3c);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x15,0x3e);
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_unit_set_trigger_mask(0x16,0x3e);
  x012_unit_set_trigger_mask(0x17,0x3e);
  x012_cell_taken(0xff8c0000,0x40);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  *(undefined4 *)((*(s16 *volatile *)0x0603CA80) + 8) = 0x20;
  *(dword *)(puVar2 + 2) = 0xfe400000;
  x012_e36(0x1d,2);
  dVar10 = 0x3f00000;
  dVar9 = dVar10;
  x012_AI(0x1d,0x1f00000,0x3f00000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_unit_set_trigger_mask(0x1d,0x3e);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_e36(0x1e,2);
    dVar9 = dVar10;
    x012_AI(0x1e,0x2100000,0x3f00000);
    x012_unit_slot_flags(0x1e);
    x012_e36(0x1e,1);
    x012_unit_set_trigger_mask(0x1e,0x3e);
  }
  iVar4 = 0x4000;
  x012_unit_slot_param(0x3e, 0x4000);
  x012_cost_fill(0x18);
  iVar4 = 0x2000;
  x012_unit_slot_param(0x3e, 0x2000);
  x012_cost_fill(0x18);
  iVar4 = 0;
  x012_unit_slot_param(0x3e, 0x0);
  x012_cost_fill(0x18);
  iVar4 = -0x2000;
  x012_unit_slot_param(0x3e, -0x2000);
  x012_cost_fill(0x18);
  iVar4 = -0x4000;
  x012_unit_slot_param(0x3e, -0x4000);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x3e,0x1d);
  x012_e19(0x3e,0x80);
  iVar4 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar4 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x3e,0x14);
  iVar4 = 0x80;
  x012_e19(0x3e,0x80);
  x012_path_xy(0x14);
  x012_path_xy(0x15);
  iVar4 = 0x15;
  x012_monster(0x14,0x15);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x15,0x3e);
  x012_e19(0x14,0x80);
  iVar4 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar4 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar4 = 0x80;
  x012_e19(0x3e,0x80);
  x012_path_xy(0x1d);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_path_xy(0x1e);
  }
  x012_path_xy(0x17);
  x012_path_xy(0x16);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_monster(0x1d,0x1e);
  }
  x012_monster(0x15,0x14);
  iVar4 = 0x16;
  x012_monster(0x17,0x16);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x1d,0x3e);
  if (*(volatile int *)&pipe_frame[20] != 0) {
    x012_unit_set_trigger_mask(0x1e,0x3e);
  }
  x012_unit_set_trigger_mask(0x15,0x3e);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x17,0x3e);
  x012_unit_set_trigger_mask(0x16,0x3e);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_e19(0x3d,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_unit_slot_param(0x3e, 0x0);
  x012_e19(0x3e,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  x012_e19(0x15,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  iVar15 = 0;
  x012_ai_return_home(0x1d);
  iVar4 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(0x18);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_unit_set_trigger_mask(0x3d,0x1d);
  x012_e19(0x3d,0x80);
  iVar4 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_set_trigger_mask(0x3e,0x1d);
  x012_e19(0x3e,0x80);
  x012_unit_set_trigger_mask(0x1d,0x14);
  iVar4 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar4 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(0x10);
  iVar4 = 0;
  x012_unit_slot_param(0x3e, 0x0);
  x012_cost_fill(0x10);
  iVar4 = 0x60;
  x012_cell_taken(0xffe80000,0x60);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x012_cost_fill(0x10);
  x012_e36(0x3e,2);
  dVar13 = 0x4300000;
  dVar9 = 0x2500000;
  x012_AI(0x3e,0x2500000,0x4300000);
  x012_cost_fill(0x20);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(0x18);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_e36(0x3e,1);
  x012_e19(0x14,0x80);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e);
  iVar4 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  x012_e36(0x3e,2);
  dVar10 = 0x4b00000;
  dVar9 = 0x2500000;
  x012_AI(0x3e,0x2500000,0x4b00000);
  x012_cost_fill(0x20);
  do {
    uVar14 = 0xfU - iVar15 & 0x1f;
    (*(volatile u16 *)0x06066160) = (ushort)(uVar14 << 10) | (ushort)(uVar14 << 5) | (ushort)uVar14;
    (*(volatile u16 *)0x06066162) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066164) = (*(volatile u16 *)0x06066160);
    (*(volatile u16 *)0x06066166) = (*(volatile u16 *)0x06066160);
    x012_cost_fill(1);
    iVar15 = iVar15 + 1;
  } while (iVar15 < 0x10);
  iVar4 = 0;
  do {
    iVar15 = x012_unit_path_to(0x3e);
    *(int *)(iVar15 + 0x1c) = *(int *)(iVar15 + 0x1c) + -0x1000;
    x012_cost_fill(1);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  dVar10 = 0x10000000;
  dVar9 = dVar10;
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  x012_cost_fill(0x30);
  (*(volatile u32 *)0x06023AF4) = 0x24;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x24);
  s1st_fade_wait();
  ((s32 (*)())f_060619F4)();
  s1st_sound_cmd(0x19);
  s1st_sound_cmd(0x22c);
  iVar4 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  if (*(volatile int *)&pipe_frame[20] != 0) {
    pcVar7 = (code *)FN(0x06060C70);
  }
  else {
    pcVar7 = (code *)FN(0x06060F04);
  }
  (*pcVar7)();
  x012_cost_fill(0x10);
  x012_e36(0x14,2);
  dVar9 = 0x4f00000;
  x012_AI(0x14,0x2400000,0x4f00000);
  x012_unit_slot_flags(0x14);
  iVar4 = 1;
  x012_e36(0x14,1);
  iVar4 = x012_unit_path_to(0x14);
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  s1st_task_remove(FN(0x0605E168));
  s1st_task_remove(FN(0x0605E1D0));
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x06060B54) void f_06060B54(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,06070180=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070204=0 --nargs 06070000=1,060700E4=2,06070180=1,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070204=2 */
  /* wait-loop cutscene: the engine exports (cost fill wait, unit setters) are answered so the whole sequence runs and returns, and only their call arguments are compared */
  int iVar1;




  
  (*(volatile u32 *)0x06023B04) = 0xa0f;
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_set_trigger_mask(0x17,0x1d);
  iVar1 = 0x1d;
  x012_unit_set_trigger_mask(0x16,0x1d);
  x012_cost_fill(0x18);
  iVar1 = 4;
  x012_e36(0x17,4);
  x012_unit_set_ai_mode(0x17);
  x012_e19(0x17,0x80);
  iVar1 = 4;
  x012_e36(0x16,4);
  x012_unit_set_ai_mode(0x16);
  x012_e19(0x16,0x80);
  x012_unit_set_trigger_mask(0x1d,0x16);
  iVar1 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar1 = 0x17;
  x012_monster(0x16,0x17);
  x012_cost_fill(0x18);
  x012_e36(0x17,3);
  iVar1 = 3;
  x012_e36(0x16,3);
  x012_unit_set_ai_mode(0x16);
  iVar1 = 1;
  x012_e36(0x17,1);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x16,0x1d);
  x012_unit_set_trigger_mask(0x17,0x1d);
  x012_e36(0x1d,3);
  x012_e36(0x17,3);
  iVar1 = 3;
  x012_e36(0x16,3);
  x012_unit_set_ai_mode(0x16);
  x012_e36(0x1d,1);
  iVar1 = 1;
  x012_e36(0x17,1);
  x012_cost_fill(0x10);
  f_06061970();
  x012_e19(0x3f,0x80);
  return;
}

ORIG(0x06060C70) void f_06060C70(undefined4 param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,06070180=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070204=0,06070084=0,0607015C=0,0607018C=0,06070198=0,060701A4=0,06070210=0,0601276C=0 --nargs 06070000=1,060700E4=2,06070180=1,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070204=2,06070084=2,0607015C=3,0607018C=3,06070198=1,060701A4=3,06070210=2,0601276C=0 */
  /* wait-loop cutscene: the engine exports (cost fill wait, unit setters) are answered so the whole sequence runs and returns, and only their call arguments are compared */
  int iVar1;




  
  x012_cost_fill(0x3c,param_2,param_3,param_4);
  x012_monster(0x14,0x15);
  x012_monster(0x17,0x16);
  iVar1 = 0x1e;
  x012_monster(0x1d,0x1e);
  x012_cost_fill(0x18);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1e, 0x1);
  x012_ai_return_home(0x1e);
  x012_e19(0x1e,0x80);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_slot_param(0x16, -0x2000);
  iVar1 = 4;
  x012_e36(0x16,4);
  x012_unit_set_ai_mode(0x16);
  x012_e19(0x16,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80);
  x012_e19(0x15,0x80);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_e19(0x14,0x80);
  x012_unit_set_trigger_mask(0x1d,0x14);
  iVar1 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_set_trigger_mask(0x1d,0x1e);
  x012_e19(0x1d,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1e, 0x1);
  x012_ai_return_home(0x1e);
  x012_e19(0x1e,0x80);
  x012_map_terrain(0x1e,1);
  s1st_jingle_wait();
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_unit_set_trigger_mask(0x1e,0x14);
  x012_e36(0x1d,3);
  iVar1 = 3;
  x012_e36(0x1e,3);
  x012_unit_set_ai_mode(0x1e);
  x012_e36(0x1d,1);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_unit_slot_param(0x15, 0x0);
  x012_e19(0x15,0x80);
  x012_e36(0x3d,3);
  x012_e36(0x1d,3);
  x012_e36(0x1e,3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x10);
  x012_unit_path_to_partial(0x3d,0x40000,0x20000);
  x012_unit_path_to_partial(0x15,0x40000,0x20000);
  x012_e36(0x1e,2);
  x012_AI(0x1e,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x1e);
  x012_e36(0x1e,1);
  x012_ai_strategy_item(0x1e,0x10000000,0x10000000);
  x012_e36(0x1d,2);
  x012_AI(0x1d,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_ai_strategy_item(0x1d,0x10000000,0x10000000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  x012_e36(0x17,2);
  x012_AI(0x17,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x17);
  x012_e36(0x17,1);
  x012_ai_strategy_item(0x17,0x10000000,0x10000000);
  x012_e36(0x16,2);
  x012_AI(0x16,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x16);
  x012_e36(0x16,1);
  x012_ai_strategy_item(0x16,0x10000000,0x10000000);
  return;
}

ORIG(0x06060F04) void f_06060F04(undefined4 param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,06070180=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070204=0 --nargs 06070000=1,060700E4=2,06070180=1,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070204=2 */
  /* wait-loop cutscene: the engine exports (cost fill wait, unit setters) are answered so the whole sequence runs and returns, and only their call arguments are compared */
  int iVar1;




  
  x012_cost_fill(0x3c,param_2,param_3,param_4);
  x012_monster(0x14,0x15);
  x012_monster(0x17,0x16);
  iVar1 = 0x1e;
  x012_monster(0x1d,0x1e);
  x012_cost_fill(0x18);
  (*(volatile u32 *)0x06023B04) = 0xa14;
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_slot_param(0x16, -0x2000);
  iVar1 = 4;
  x012_e36(0x16,4);
  x012_unit_set_ai_mode(0x16);
  x012_e19(0x16,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80);
  x012_e19(0x15,0x80);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_e19(0x14,0x80);
  iVar1 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_unit_slot_param(0x15, 0x0);
  x012_e19(0x15,0x80);
  x012_e36(0x3d,3);
  x012_e36(0x1d,3);
  x012_e36(0x1e,3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x10);
  x012_unit_path_to_partial(0x3d,0x40000,0x20000);
  x012_unit_path_to_partial(0x15,0x40000,0x20000);
  x012_e36(0x1d,2);
  x012_AI(0x1d,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_ai_strategy_item(0x1d,0x10000000,0x10000000);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  x012_e36(0x17,2);
  x012_AI(0x17,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x17);
  x012_e36(0x17,1);
  x012_ai_strategy_item(0x17,0x10000000,0x10000000);
  x012_e36(0x16,2);
  x012_AI(0x16,0x2300000,0x3f00000);
  x012_unit_slot_flags(0x16);
  x012_e36(0x16,1);
  x012_ai_strategy_item(0x16,0x10000000,0x10000000);
  return;
}

static inline __attribute__((always_inline)) s32 f_sar8(s32 n)
{
    register s32 r4 __asm__("r4") = n;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
    return r4;
}
ORIG(0x060615EC) void f_060615EC(void)
{
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  short *psVar9;
  int iVar10;
  
  psVar9 = ((short *)((u8 *)pipe_frame + 0x0));
  s1st_memcpy((int)((short *)((u8 *)pipe_frame + 0x0)),0x6061278,0x22);
  iVar10 = 0;
  f_06062FAC(0x400b,0x2400000,0x3700000);
  do {
    iVar2 = s1st_rand16();
    iVar2 = iVar2 >> 4;
    iVar4 = iVar2;
    if (iVar2 < 0) {
      iVar4 = iVar2 + 0x1f;
    }
    iVar3 = s1st_rand16();
    iVar3 = iVar3 >> 4;
    iVar5 = iVar3;
    if (iVar3 < 0) {
      iVar5 = iVar3 + 0x1f;
    }
    f_06062FAC((int)*psVar9,(0x10 - (iVar3 + (iVar5 >> 5) * -0x20)) * 0x10000,
               (0x10 - (iVar2 + (iVar4 >> 5) * -0x20)) * 0x10000, 0x20);
    iVar2 = f_06062DE4((int)*psVar9);
    *(dword *)(iVar2 + 0x38) = 0x10000;
    *(dword *)(iVar2 + 0x34) = 0x20000;
    iVar5 = s1st_rand16();
    iVar3 = s1st_rand16();
    iVar5 = iVar5 >> 4;
    iVar4 = iVar5;
    if (iVar5 < 0) {
      iVar4 = iVar5 + 0xf;
    }
    iVar3 = iVar3 >> 4;
    iVar6 = iVar3;
    if (iVar3 < 0) {
      iVar6 = iVar3 + 0xf;
    }
    uVar7 = iVar3 + (iVar6 >> 4) * -0x10 + iVar5 + (iVar4 >> 4) * -0x10;
    *(int *)(iVar2 + 0x10) = (((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1) + -0x10) * 0x10000;
    *(undefined1 *)(iVar2 + 0x5d) = 3;
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    iVar5 = iVar5 + iVar4;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 3;
    }
    *(int *)(iVar2 + 0x1c) = (iVar5 >> 2) + 0x4ccc;
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    iVar5 = iVar5 + iVar4;
    if (iVar5 < 0) {
      iVar5 = iVar5 + 3;
    }
    iVar4 = (iVar5 >> 2) + 0x4ccc;
    *(int *)(iVar2 + 0x20) = iVar4;
    *(int *)(iVar2 + 0x24) = iVar4;
    iVar4 = s1st_rand16();
    *(short *)(iVar2 + 6) = (short)iVar4;
    iVar4 = s1st_rand16();
    *(short *)(iVar2 + 8) = (short)iVar4;
    iVar4 = s1st_rand16();
    *(short *)(iVar2 + 10) = (short)iVar4;
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    *(int *)(iVar2 + 0x4c) = (iVar4 + iVar5) / 10 + 0x10000;
    *(dword *)(iVar2 + 0x48) = 0x8000;
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    *(dword *)(iVar2 + 0x2c) = (iVar4 + iVar5) * -2 - 0xa0000;
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    iVar4 = iVar4 >> 4;
    iVar6 = iVar4;
    if (iVar4 < 0) {
      iVar6 = iVar4 + 0xff;
    }
    iVar6 = f_sar8(iVar6);
    iVar3 = iVar5 >> 4;
    iVar5 = iVar3;
    if (iVar3 < 0) {
      iVar5 = iVar3 + 0xff;
    }
    iVar5 = f_sar8(iVar5);
    uVar7 = (iVar4 - (iVar6 << 8)) + (iVar3 - (iVar5 << 8));
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    iVar4 = iVar4 >> 4;
    iVar6 = iVar4;
    if (iVar4 < 0) {
      iVar6 = iVar4 + 0xff;
    }
    iVar6 = f_sar8(iVar6);
    iVar3 = iVar5 >> 4;
    iVar5 = iVar3;
    if (iVar3 < 0) {
      iVar5 = iVar3 + 0xff;
    }
    iVar5 = f_sar8(iVar5);
    uVar8 = (iVar4 - (iVar6 << 8)) + (iVar3 - (iVar5 << 8));
    f_06062F2C((int)*psVar9,(0x80 - ((int)(uVar8 + ((uVar8 & 0x80000000) != 0)) >> 1)) * 0x10000,
               (0x80 - ((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1)) * 0x10000);
    iVar10 = iVar10 + 1;
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    uVar7 = (iVar4 + iVar5) * 5;
    *(dword *)(iVar2 + 0x28) = 0x30000 - ((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1);
    iVar4 = s1st_rand16();
    iVar5 = s1st_rand16();
    uVar7 = (iVar4 + iVar5) * 5;
    *(dword *)(iVar2 + 0x30) = 0x30000 - ((int)(uVar7 + ((uVar7 & 0x80000000) != 0)) >> 1);
    sVar1 = *psVar9;
    psVar9 = psVar9 + 1;
    f_06062E7C((int)sVar1,0x60641b4);
  } while (iVar10 < 0x10);
  return;
}

ORIG(0x06061970) void f_06061970(void)
{
  int a1;
  int a2;

  int iVar1;
  int iVar2;
  char cVar3;


  
  cVar3 = -1;
  iVar2 = -1;
  iVar1 = 0;
  do {
    if (iVar1 < 10) {
      x006_light_tint(-1,-1,-1);
    }
    a1 = (int)(char)iVar2;
    a2 = a1;
    f_06061B08((int)cVar3,a1,a2);
    if (-0xd < iVar2) {
      iVar2 = iVar2 + -1;
    }
    cVar3 = cVar3 + -1;
    if ((iVar1 == 5) || (iVar1 == 9)) {
      x002_flag_set(0x111);
    }
    x012_cost_fill(1);
    iVar1 = iVar1 + 1;
    x002_flag_clear(0x111);
  } while (iVar1 < 0x10);
  return;
}

ORIG(0x06063284) int f_06063284(int param_1)
{
  int iVar2;
  word *pwVar3;
  int iVar4;
  int iVar5;
  volatile short *psVar6;
  volatile ushort *puVar7;
  int iVar8;
  int iVar9;
  unsigned int uVar10;
  
  iVar8 = *(int *)(param_1 + 0xc);
  iVar9 = iVar8;
  if (iVar8 < 0) {
    iVar9 = iVar8 + 7;
  }
  iVar9 = (iVar9 >> 3) + 1;
  pwVar3 = (word *)0x60b0000;
  iVar4 = 0;
  if (0 < iVar8 << 2) {
    do {
      *pwVar3 = 0x4210;
      iVar4 = iVar4 + 1;
      asm volatile("" : "+r"(iVar4));
      pwVar3 = pwVar3 + 1;
    } while (iVar4 < iVar8 << 2);
  }
  iVar4 = s1st_vdp1_slot_find_free();
  iVar2 = s1st_vdp1_slot_alloc(iVar4,8,iVar9 * 8,2,0x60b0000,-1);
  iVar4 = iVar2 + 0xda400000;
  if (iVar4 < 0) {
    iVar4 = iVar2 + -0x25bffff9;
  }
  uVar10 = (u16)(iVar4 >> 3);
  iVar5 = 0;
  if (0 < iVar8) {
    psVar6 = (volatile short *)(*(int *)(param_1 + 0x10) + 8);
    puVar7 = (volatile ushort *)(*(int *)(param_1 + 0x10) + 4);
    do {
      iVar5 = iVar5 + 1;
      asm volatile("" : "+r"(iVar5), "+r"(psVar6), "+r"(puVar7));
      *puVar7 = *puVar7 | 4;
      *psVar6 = uVar10 + (iVar5 - 1);
      psVar6 = psVar6 + 6;
      puVar7 = puVar7 + 6;
    } while (iVar5 < iVar8);
  }
  return iVar2;
}

ORIG(0x06063334) void f_06063334(int param_1,undefined2 *param_2,undefined2 param_3)
{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0xc);
  iVar1 = 0;
  if (0 < iVar2) {
    do {
      *param_2 = param_3;
      iVar1 = iVar1 + 1;
      asm volatile("" : "+r"(iVar1));
      param_2 = param_2 + 1;
    } while (iVar1 < iVar2);
  }
  return;
}

