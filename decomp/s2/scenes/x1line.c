/* X1LINE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_print_str ((s32 (*)())FN1ST(0x0600D298))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F914 ((s32 (*)())FN(0x0605F914))
#define f_0605F98C ((s32 (*)())FN(0x0605F98C))
void f_0605E06C(undefined4 param_1,int param_2,int param_3);
void f_0605E148(void);
void f_0605E1E8(void);
void f_0605E244(void);
void f_0605E2A0(void);
void f_0605E2FC(int param_1,undefined4 param_2,int param_3,int param_4,undefined2 param_5, undefined4 param_6);
void f_0605E3CC(int param_1,int param_2,int param_3,undefined2 param_4);
void f_0605E478(void);
void f_0605E498(void);
void f_0605E4C4(void);
void f_0605E4F0(void);
void f_0605E51C(void);
void f_0605E53C(void);
void f_0605E56C(void);
void f_0605E59C(void);
void f_0605E5C8(void);
void f_0605E5F4(void);
void f_0605E620(int param_1);
undefined4 f_0605E6AC(void);
void f_0605E6E8(int param_1);
void f_0605E760(int param_1);
void f_0605E7D8(int param_1);
void f_0605E850(int param_1);
void f_0605E8DC(int param_1);
void f_0605EA1C(int param_1);
void f_0605EAC8(int param_1);

ORIG(0x0605E06C) void f_0605E06C(undefined4 param_1,int param_2,int param_3)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x831);
  if (iVar1 == 0) {
    x002_flag_set(0x831);
    x002_remove_item(param_2,param_3);
    x002_cutscene_begin();
    x022_actor_turn_toward(0x4a,0x14);
    x022_wait(5);
    x022_actor_balloon(0x4a,4);
    s1st_sound_cmd(0x243);
    x022_actor_hop(0x4a,2);
    x022_wait(0xf);
    x022_actor_balloon(0x4a,4);
    s1st_sound_cmd(0x243);
    x022_actor_hop(0x4a,2);
    x022_wait(0xf);
    s1st_sound_cmd(0x243);
    x022_actor_hop(0x4a,2);
    x022_wait(0xf);
    x022_actor_run_script_tgt(0x4a,0x14,0x60616e0);
    x002_cutscene_end();
    x002_flag_set(0x833);
  }
  return;
}

ORIG(0x0605E148) void f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x42,0x14);
  (*(volatile u32 *)0x06023B04) = 0x96b;
  x022_say(0x42,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    x002_flag_clear(0x832);
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  else {
    x002_flag_set(0x832);
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  x022_say(0x42,0x80);
  x022_actor_turn_to(0x42,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E8) void f_0605E1E8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_balloon(0x48,0);
  s1st_sound_cmd(0x243);
  x022_actor_hop(0x48,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E244) void f_0605E244(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_balloon(0x49,0);
  s1st_sound_cmd(0x243);
  x022_actor_hop(0x49,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2A0) void f_0605E2A0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_balloon(0x4a,4);
  s1st_sound_cmd(0x243);
  x022_actor_turn_toward(0x4a,0x14);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2FC) void f_0605E2FC(int param_1,undefined4 param_2,int param_3,int param_4,undefined2 param_5, undefined4 param_6)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(param_1);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = param_5;
  f_0605F914(param_2,param_6);
  f_0605F98C(param_2);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,param_3 << 0x10,param_4 << 0x10);
  x022_wait(10);
  *(int *)((*(volatile u32 *)0x0602A06C) + 4) = param_1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3CC) void f_0605E3CC(int param_1,int param_2,int param_3,undefined2 param_4)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(param_1);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = param_4;
  x022_actor_set_speed(0x14,0x30000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,param_2 << 0x10,param_3 << 0x10);
  x022_wait(7);
  *(int *)((*(volatile u32 *)0x0602A06C) + 4) = param_1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E478) void f_0605E478(void)
{
  undefined4 uVar1;
  
  f_0605E3CC(1,0x350,0x630,0xffffc000);
  return;
}

ORIG(0x0605E498) void f_0605E498(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(2,0x4c,0x350,0x530,0xffffc000,0x6061f0c);
  return;
}

ORIG(0x0605E4C4) void f_0605E4C4(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(3,0x61,0x370,0x450,0xffffd400,0x6061f0c);
  return;
}

ORIG(0x0605E4F0) void f_0605E4F0(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(4,0x62,0x370,0x3f0,0xffffc000,0x6061f0c);
  return;
}

ORIG(0x0605E51C) void f_0605E51C(void)
{
  undefined4 uVar1;
  
  f_0605E3CC(5,0x490,0x370,0xffff9400);
  return;
}

ORIG(0x0605E53C) void f_0605E53C(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(6,0x107,0x540,0x380,0x6c00,0x6061f6c);
  return;
}

ORIG(0x0605E56C) void f_0605E56C(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(7,0x145,0x570,0x410,0x3000,0x6061f6c);
  return;
}

ORIG(0x0605E59C) void f_0605E59C(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(8,0x49,0x510,0x4d0,0,0x6061f6c);
  return;
}

ORIG(0x0605E5C8) void f_0605E5C8(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(9,0x4a,0x470,0x590,0xffff8000,0x6061f0c);
  return;
}

ORIG(0x0605E5F4) void f_0605E5F4(void)
{
  undefined4 uVar1;
  
  f_0605E2FC(10,0x4b,0x4d0,0x630,0x4000,0x6061f6c);
  return;
}

ORIG(0x0605E620) void f_0605E620(int param_1)
{
  int iVar1;
  code *pcVar2;
  dword dVar3;
  dword dVar4;
  
  iVar1 = x002_flag_test(0x831);
  if (iVar1 != 0) {
    iVar1 = x002_flag_test(0x833);
    if (iVar1 == 0) {
      dVar3 = 0x10000000;
      pcVar2 = (code *)0x60701a4;
      dVar4 = dVar3;
    }
    else {
      iVar1 = x022_actor_get(0x14);
      if (iVar1 != 0) {
        x022_actor_set_pos(param_1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_run_script_tgt(param_1,0x14,0x60616e0);
      dVar3 = 0x80000;
      pcVar2 = (code *)0x607015c;
      dVar4 = 0x40000;
    }
    (*pcVar2)(param_1,dVar3,dVar4);
  }
  return;
}

ORIG(0x0605E6AC) undefined4 f_0605E6AC(void)
{
  int a1;
  
  x022_set_color_base(0,0,0);
  f_0605E620(0x4a);
  a1 = s1st_text_cell_addr(10,2);
  s1st_print_str(0x605e6a0,a1);
  return 0;
}

ORIG(0x0605E6E8) void f_0605E6E8(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x0606106C));
  iVar1 = s1st___sdivsi3(iVar1 + 0x10000,(*(volatile u32 *)0x06061070));
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)0x0606106C) = (*(volatile s16 *)0x0606106C) + 0x200;
  if ((*(volatile s16 *)0x0606106C) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)0x06061070) = 0x18;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)0x06061070) = 0x40, 0xa0 < iVar1)) {
      (*(volatile u32 *)0x06061070) = 0x30;
    }
  }
  return;
}

ORIG(0x0605E760) void f_0605E760(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06061094));
  iVar1 = s1st___sdivsi3(iVar1 + 0x10000,(*(volatile u32 *)0x06061098));
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)0x06061094) = (*(volatile s16 *)0x06061094) + 0x200;
  if ((*(volatile s16 *)0x06061094) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)0x06061098) = 0x20;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)0x06061098) = 0x40, 0xa0 < iVar1)) {
      (*(volatile u32 *)0x06061098) = 0x30;
    }
  }
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060610BC));
  iVar1 = s1st___sdivsi3(iVar1 + 0x10000,(*(volatile u32 *)0x060610C0));
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)0x060610BC) = (*(volatile s16 *)0x060610BC) + 0x200;
  if ((*(volatile s16 *)0x060610BC) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)0x060610C0) = 0x18;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)0x060610C0) = 0x40, 0xa0 < iVar1)) {
      (*(volatile u32 *)0x060610C0) = 0x30;
    }
  }
  return;
}

ORIG(0x0605E850) void f_0605E850(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060621FC));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(word *)(param_1 + 8) = (short)(iVar1 >> 5) - 0x1000;
  (*(volatile s16 *)0x060621FC) = (*(volatile s16 *)0x060621FC) + 0x16c;
  return;
}

ORIG(0x0605E8DC) void f_0605E8DC(int param_1)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06062200));
  uVar2 = iVar1 + 0x10000;
  *(short *)(param_1 + 6) =
       *(short *)(param_1 + 6) + 0x200U +
       (short)((int)uVar2 / 0x30) + (short)((int)uVar2 >> 0x1f) +
       (ushort)((uVar2 & 0x80000000) != 0);
  (*(volatile s16 *)0x06062200) = (*(volatile s16 *)0x06062200) + 0x91;
  return;
}

ORIG(0x0605EA1C) void f_0605EA1C(int param_1)
{
  int iVar1;
  undefined2 *puVar2;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x0606114C));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x1f;
  }
  *(word *)(param_1 + 8) = (short)(iVar1 >> 5) + 0xb000;
  (*(volatile s16 *)0x0606114C) = (*(volatile s16 *)0x0606114C) + 0x222;
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06061144));
  puVar2 = (undefined2 *)(param_1 + 6);
  iVar1 = s1st___sdivsi3(iVar1 + 0x10000,(*(volatile u32 *)0x06061148));
  *puVar2 = (short)iVar1;
  (*(volatile s16 *)0x06061144) = (*(volatile s16 *)0x06061144) + 0x200;
  if ((*(volatile s16 *)0x06061144) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)0x06061148) = 0x40;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)0x06061148) = 0x60, 0xa0 < iVar1)) {
      (*(volatile u32 *)0x06061148) = 0x48;
    }
  }
  return;
}

ORIG(0x0605EAC8) void f_0605EAC8(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06061144));
  iVar1 = s1st___sdivsi3(iVar1 + 0x10000,(*(volatile u32 *)0x06061148));
  *(short *)(param_1 + 6) =
       (short)((int)((int)(short)iVar1 + (uint)(((int)(short)iVar1 & 0x80000000U) != 0)) >> 1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E898(int param_1);

ORIG(0x0605E898) void f_0605E898(int param_1)
{
  int iVar1;

  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060621FE));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  *(word *)(param_1 + 8) = (iVar1 >> 6) + 0x8000;
  (*(volatile s16 *)0x060621FE) = (*(volatile s16 *)0x060621FE) + 0x38e;
  return;
}

