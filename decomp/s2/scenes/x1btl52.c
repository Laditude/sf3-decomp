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
#define f_0605E06C ((s32 (*)())0x0605E06C)
#define f_06061904 ((s32 (*)())0x06061904)
#define f_06061B08 ((s32 (*)())0x06061B08)
#define f_06061B78 ((s32 (*)())0x06061B78)
#define f_06062DE4 ((s32 (*)())0x06062DE4)
#define f_06062FAC ((s32 (*)())0x06062FAC)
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
    pcVar1 = (code *)0x605e3e8;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
      return 0;
    }
    f_06061B78();
    pcVar1 = (code *)0x605f128;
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
  s1st_task_add(0x606133c,0x100);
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
  s1st_task_remove(0x606133c);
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
  x012_cost_fill(1,a1,param_3,param_4,in_pr,unaff_r10);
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
#define f_06061970 ((s32 (*)())0x06061970)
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

