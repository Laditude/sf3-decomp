/* X1OBA_IN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_0605F920 ((s32 (*)())FN(0x0605F920))
#define f_0605F9A0 ((s32 (*)())FN(0x0605F9A0))
#define f_0605FB18 ((s32 (*)())FN(0x0605FB18))
#define f_0605FBB0 ((s32 (*)())FN(0x0605FBB0))
#define f_060603D8 ((s32 (*)())FN(0x060603D8))
#define f_0606048C ((s32 (*)())FN(0x0606048C))
void f_0605E0A0(void);
void f_0605E1A4(void);
void f_0605E2A8(void);
int f_0605E3C0(void);
int f_0605E42C(void);
int f_0605E498(void);
int f_0605E504(void);
int f_0605E570(void);
int f_0605E59C(void);
int f_0605E5C8(void);
int f_0605E5FC(void);
int f_0605E630(void);
int f_0605E664(void);
void f_0605E6F8(void);
void f_0605E7F0(void);
void f_0605E890(void);
int f_0605E930(void);
undefined4 f_0605E968(void);
void f_0605EB20(int param_1);
void f_0605EB38(int param_1);
void f_0605EBD8(int param_1);
void f_0605EBF0(int param_1);
void f_0605EC90(void);
void f_0605ED44(int param_1,ushort param_2,uint param_3);
void f_0605ED94(void);
void f_0605EDE0(void);
undefined4 f_0605EFE4(void);
void f_060602A0(uint param_1,short param_2,short param_3);
void f_0606058C(int param_1);

ORIG(0x0605E0A0) void f_0605E0A0(void)
{
  bool bVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  iVar2 = x022_actor_get(0);
  if (*(short *)(iVar2 + 8) < 0) {
    iVar2 = x022_actor_get(0);
    bVar1 = 0x1fff < -(int)*(short *)(iVar2 + 8);
  }
  else {
    iVar2 = x022_actor_get(0);
    bVar1 = (short)0x1fff < *(short *)(iVar2 + 8);
  }
  if (bVar1) {
    iVar2 = x002_flag_test(0x43e);
    if (iVar2 == 0) {
      iVar2 = x002_flag_test(0x43f);
      if (iVar2 == 0) goto LAB_0605e12c;
      (*(volatile u32 *)0x06023B04) = 0x96b;
    }
    else {
      iVar2 = x002_flag_test(0x43f);
      if (iVar2 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x969;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x96d;
      }
    }
    x022_say(0x3d,0x80);
  }
  else {
LAB_0605e12c:
    bank_s1_file_load(0x15d,0x6078000);
    s1st_load_wait();
    x033_set_class(0x3d,5, 0x9af, 0x9a6);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1A4) void f_0605E1A4(void)
{
  bool bVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  x022_wait(10);
  iVar2 = x022_actor_get(0);
  if (*(short *)(iVar2 + 8) < 0) {
    iVar2 = x022_actor_get(0);
    bVar1 = 0x1fff < -(int)*(short *)(iVar2 + 8);
  }
  else {
    iVar2 = x022_actor_get(0);
    bVar1 = (short)0x1fff < *(short *)(iVar2 + 8);
  }
  if (bVar1) {
    iVar2 = x002_flag_test(0x43d);
    if (iVar2 == 0) {
      iVar2 = x002_flag_test(0x43f);
      if (iVar2 == 0) goto LAB_0605e230;
      (*(volatile u32 *)0x06023B04) = 0x96c;
    }
    else {
      iVar2 = x002_flag_test(0x43f);
      if (iVar2 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x967;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x96e;
      }
    }
    x022_say(0x3e,0x80);
  }
  else {
LAB_0605e230:
    bank_s1_file_load(0x15d,0x6078000);
    s1st_load_wait();
    x033_level_to(0x3e,0x69, 0x9dc, 0x9a6);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2A8) void f_0605E2A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  x022_wait(10);
  iVar1 = x022_actor_get(0);
  if ((short)(*(short *)(iVar1 + 8) + 0xc000U) < 0) {
    iVar1 = x022_actor_get(0);
    iVar1 = -(int)(short)(*(short *)(iVar1 + 8) + 0xc000);
  }
  else {
    iVar1 = x022_actor_get(0);
    iVar1 = (int)(short)(*(short *)(iVar1 + 8) + 0xc000);
  }
  if (iVar1 < 0x2000) {
LAB_0605e342:
    bank_s1_file_load(0x15d,0x6078000);
    s1st_load_wait();
    x033_level_to(0x3f,0x71, 0xa0a, 0x9a6);
  }
  else {
    iVar1 = x002_flag_test(0x43d);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x43e);
      if (iVar1 == 0) goto LAB_0605e342;
      (*(volatile u32 *)0x06023B04) = 0x96a;
    }
    else {
      iVar1 = x002_flag_test(0x43e);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x968;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x96f;
      }
    }
    x022_say(0x3f,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C0) int f_0605E3C0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x440);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x40,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E42C) int f_0605E42C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x441);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E498) int f_0605E498(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x442);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E504) int f_0605E504(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x443);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E570) int f_0605E570(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606058C(0x9a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E59C) int f_0605E59C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606058C(0x9a2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E5C8) int f_0605E5C8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606048C(1,0x53,0x41,0x43,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E5FC) int f_0605E5FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606048C(2,0x96,0x41,0x43,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E630) int f_0605E630(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0606048C(3,0x70,0x41,0x43,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E664) int f_0605E664(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060603D8(4,0x95,0x41,0x43,0x1e,0x7a7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E6F8) void f_0605E6F8(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x288);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605FBB0(0x8a,0x6060754);
    x022_wait(0x12);
    s1st_sound_cmd(0x231);
    x022_actor_wait_script(0x8a);
    x022_wait(0x10);
    f_0605FBB0(0x38,0x60608f4);
    f_0605FBB0(0x92,0x6060968);
    f_0605FBB0(0x47,0x606098c);
    x002_cutscene_end();
    pcVar2 = (code *)0x602a09c;
  }
  else {
    x002_cutscene_begin();
    f_0605FBB0(0x8a,0x6060778);
    x022_wait(0x12);
    s1st_sound_cmd(0x231);
    x022_actor_wait_script(0x8a);
    x022_wait(0x10);
    f_0605FBB0(0x38,0x606079c);
    f_0605FBB0(0x92,0x606079c);
    f_0605FBB0(0x47,0x606079c);
    x002_cutscene_end();
    pcVar2 = (code *)0x602a0a8;
  }
  (*pcVar2)(0x288);
  return;
}

ORIG(0x0605E7F0) void f_0605E7F0(void)
{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  dword a2;
  
  x002_cutscene_begin();
  iVar3 = f_0605FB18(0x92);
  uVar2 = *(ushort *)(iVar3 + 6) >> 0xc;
  bVar1 = 2 < (ushort)(uVar2 - 7);
  if (((bVar1) && ((ushort)bVar1 < (ushort)(uVar2 - 0xe))) && (uVar2 != 0)) {
    x022_actor_set_anim(0,2);
    a2 = 0x5000000;
  }
  else {
    x022_actor_set_anim(0,2);
    a2 = 0x5800000;
  }
  x022_actor_walk_to(0,0x3400000,a2);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E890) void f_0605E890(void)
{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  dword a2;
  
  x002_cutscene_begin();
  iVar3 = f_0605FB18(0x92);
  uVar2 = *(ushort *)(iVar3 + 6) >> 0xc;
  bVar1 = 2 < (ushort)(uVar2 - 7);
  if (((bVar1) && ((ushort)bVar1 < (ushort)(uVar2 - 0xe))) && (uVar2 != 0)) {
    x022_actor_set_anim(0,2);
    a2 = 0x5800000;
  }
  else {
    x022_actor_set_anim(0,2);
    a2 = 0x4e00000;
  }
  x022_actor_walk_to(0,0x3400000,a2);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E930) int f_0605E930(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E968) undefined4 f_0605E968(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x43d), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1)) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  else {
    iVar1 = x022_actor_get(0x3d);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x43e), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1)) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  else {
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x43f), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1)) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  else {
    iVar1 = x022_actor_get(0x3f);
    *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  }
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x441), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3)) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x440), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3)) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x443), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4)) {
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x38c);
  if (((iVar1 == 0) || (iVar1 = x002_flag_test(0x442), iVar1 != 0)) ||
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4)) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  return 0;
}

ORIG(0x0605EB20) void f_0605EB20(int param_1)
{
  (*(volatile s16 *)0x060613E8) = (*(volatile s16 *)0x060613E8) + 0x91;
  *(short *)(param_1 + 6) = (*(volatile s16 *)0x060613E8);
  return;
}

ORIG(0x0605EB38) void f_0605EB38(int param_1)
{
  int iVar1;
  
  if (((*(volatile u16 *)0x060613E8) < 0x2d82) || ((short)(*(volatile u16 *)0x060613E8) < (short)0xad82)) {
    iVar1 = s1st_cos((s16)((int)(short)(*(volatile u16 *)0x060613E8)));
    iVar1 = s1st_slMulFX(iVar1,0x1c0000);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    *(int *)(param_1 + 0x10) = -iVar1;
    *(int *)(param_1 + 0x40) = -iVar1;
    *(undefined1 *)(param_1 + 0x5d) = 0;
    (*(volatile s8 *)0x060608F0) = '\x01';
  }
  else {
    *(undefined1 *)(param_1 + 0x5d) = 3;
    if (((*(volatile s8 *)0x060608F0) != '\0') && ((int)0xfffa0000 < *(int *)(param_1 + 0x10))) {
      s1st_sound_cmd(0x24c);
      (*(volatile s8 *)0x060608F0) = '\0';
    }
  }
  return;
}

ORIG(0x0605EBD8) void f_0605EBD8(int param_1)
{
  (*(volatile s16 *)0x060613DE) = (*(volatile s16 *)0x060613DE) + 0x91;
  *(short *)(param_1 + 6) = (*(volatile s16 *)0x060613DE);
  return;
}

ORIG(0x0605EBF0) void f_0605EBF0(int param_1)
{
  int iVar1;
  
  if (((*(volatile u16 *)0x060613DE) < 0x2d82) || ((short)(*(volatile u16 *)0x060613DE) < (short)0xad82)) {
    iVar1 = s1st_cos((s16)((int)(short)(*(volatile u16 *)0x060613DE)));
    iVar1 = s1st_slMulFX(iVar1,0x1c0000);
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    *(int *)(param_1 + 0x10) = -iVar1;
    *(int *)(param_1 + 0x40) = -iVar1;
    *(undefined1 *)(param_1 + 0x5d) = 0;
    (*(volatile s8 *)0x06060988) = '\x01';
  }
  else {
    *(undefined1 *)(param_1 + 0x5d) = 3;
    if (((*(volatile s8 *)0x06060988) == '\x01') && ((int)0xfffa0000 < *(int *)(param_1 + 0x10))) {
      s1st_sound_cmd(0x24c);
      (*(volatile s8 *)0x06060988) = '\0';
    }
  }
  return;
}

ORIG(0x0605EC90) void f_0605EC90(void)
{
  int iVar1;
  int pipe_r0;
  
  (*(byte *volatile *)0x060613E4) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x060613E4) & 2) == 0) {
    (*(volatile u32 *)0x060613E0) = 0x29210c;
    (*(volatile u16 *)0x060613DC) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x060613E0) = 0x60a000c;
    (*(volatile u16 *)0x060613DC) = (*(volatile s16 *)0x060A0008);
  }
  f_0605F920();
  pipe_r0 = ((s32 (*)())f_0605F9A0)(0x6060a70);
  iVar1 = x002_flag_test(0x38c);
  if (iVar1 == 0) {
    x006_light_set_vector
              ((int)*(short *)((*(byte *volatile *)0x060613E4) + MAPHDR_S12(0x44)) << 0x10,
               (int)*(short *)((*(byte *volatile *)0x060613E4) + MAPHDR_S12(0x46)) << 0x10,0x8000000);
    iVar1 = pipe_r0;
  }
  (*(volatile u16 *)0x060613E8) = 0xe000;
  (*(volatile u16 *)0x060613DE) = 0x2000;
  return;
}

ORIG(0x0605ED44) void f_0605ED44(int param_1,ushort param_2,uint param_3)
{
  int iVar1;
  uint *puVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  puVar2 = (uint *)((*(volatile u32 *)0x060613E0) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)((*puVar2 & 0x7fffffff) + 0xc);
    iVar5 = 0;
    if (0 < iVar4) {
      puVar3 = (ushort *)(*(int *)((*puVar2 & 0x7fffffff) + 0x10) + 2);
      do {
        if (*puVar3 == param_3) {
          *puVar3 = param_2;
        }
        iVar5 = iVar5 + 1;
        puVar3 = puVar3 + 6;
      } while (iVar5 < iVar4);
    }
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 8);
  return;
}

ORIG(0x0605ED94) void f_0605ED94(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x38c);
  if (iVar1 == 0) {
    f_0605ED44(0x38,0x3a,0xc);
    f_0605ED44(0x92,0x3a,0xc);
    f_0605ED44(0x47,0x3a,0xc);
    x006_light_tint(-7,-5,-1);
  }
  return;
}

ORIG(0x0605EDE0) void f_0605EDE0(void)
{
  short sVar1;
  int iVar2;
  undefined1 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  char cVar8;
  
  cVar8 = '\0';
  iVar2 = x002_flag_test(0x38c);
  if (iVar2 == 0) {
    cVar8 = '\b';
  }
  iVar2 = 0;
  puVar3 = (undefined1 *)0x6061350;
  do {
    *puVar3 = 0;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar3 = (undefined1 *)0x6061350;
    break;
  case 2:
    (*(volatile u8 *)0x06061355) = 1;
    s1st_sound_cmd(0xf2);
    s1st_sound_cmd(0x229);
    goto LAB_0605ee70;
  case 3:
    puVar3 = (undefined1 *)0x6061351;
    break;
  case 4:
    puVar3 = (undefined1 *)0x6061352;
    break;
  case 5:
    puVar3 = (undefined1 *)0x6061354;
    break;
  default:
    iVar2 = 0;
    puVar3 = (undefined1 *)0x6061350;
    do {
      *puVar3 = 1;
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar2 < 0x10);
    goto LAB_0605ee70;
  }
  *puVar3 = 1;
LAB_0605ee70:
  (*(volatile s16 *)0x0606134C) = 4;
  (*(volatile s16 *)0x06061348) = 4;
  (*(volatile s16 *)0x0606134E) = -1;
  (*(volatile s16 *)0x0606134A) = -1;
  iVar2 = 0;
  do {
    iVar6 = 0;
    do {
      iVar5 = iVar2 * 4 + iVar6;
      pcVar7 = (char *)(iVar5 + 0x6061350);
      if (*pcVar7 == '\0') {
        cVar4 = -0x34;
      }
      else {
        if (iVar6 < (*(volatile s16 *)0x06061348)) {
          (*(volatile s16 *)0x06061348) = (short)iVar6;
        }
        if ((short)(*(volatile s16 *)0x0606134A) < iVar6) {
          (*(volatile s16 *)0x0606134A) = (short)iVar6;
        }
        if (iVar2 < (*(volatile s16 *)0x0606134C)) {
          (*(volatile s16 *)0x0606134C) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x0606134E) < iVar2) {
          (*(volatile s16 *)0x0606134E) = (short)iVar2;
        }
        cVar4 = ((char)iVar5 + cVar8) * '\x04' + -0x40;
      }
      iVar6 = iVar6 + 1;
      *pcVar7 = cVar4;
    } while (iVar6 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x06061348) == 4) {
    (*(volatile s16 *)0x0606134C) = 0;
    (*(volatile s16 *)0x06061348) = 0;
    (*(volatile s16 *)0x0606134E) = 0x800;
    (*(volatile s16 *)0x0606134A) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06061348) = (*(volatile s16 *)0x06061348) * 0x200;
    (*(volatile s16 *)0x0606134A) = ((*(volatile s16 *)0x0606134A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x0606134E);
    (*(volatile s16 *)0x0606134E) = (4 - (*(volatile s16 *)0x0606134C)) * 0x200;
    (*(volatile s16 *)0x0606134C) = sVar1 * 0x200;
    s1st_0CE84(0x6061350);
  }
  return;
}

ORIG(0x0605EFE4) undefined4 f_0605EFE4(void)
{
  f_0605EC90();
  s1st_task_add(FN(0x0605FA10),0x100);
  f_0605ED94();
  f_0605EDE0();
  s1st_task_add(FN(0x0605EF8C),0x100);
  return 0;
}

ORIG(0x060602A0) void f_060602A0(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa5b,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa5a,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0606058C) void f_0606058C(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x606133c) + 0xa5a;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

