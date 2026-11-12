/* X1L_RM01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E700 ((s32 (*)())FN(0x0605E700))
#define f_0605E7B4 ((s32 (*)())FN(0x0605E7B4))
#define f_0605EA60 ((s32 (*)())FN(0x0605EA60))
#define f_0605F7F4 ((s32 (*)())FN(0x0605F7F4))
#define f_0605F88C ((s32 (*)())FN(0x0605F88C))
#define f_0605F904 ((s32 (*)())FN(0x0605F904))
#define f_06060D50 ((s32 (*)())FN(0x06060D50))
#define f_06060F74 ((s32 (*)())FN(0x06060F74))
void f_0605E118(void);
void f_0605E17C(void);
void f_0605E1E0(void);
void f_0605E300(void);
void f_0605E35C(void);
void f_0605E3DC(void);
void f_0605E45C(void);
void f_0605E4DC(void);
void f_0605E564(void);
void f_0605E5F0(void);
void f_0605E634(void);
void f_0605E678(void);
undefined4 f_0605E764(void);
void f_0605E854(char param_1);

ORIG(0x0605E118) void f_0605E118(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x174,0x6078000);
  x033_set_class(0x4d,5, 0x9a0, 0x997);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E17C) void f_0605E17C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x174,0x6078000);
  x033_level_to(0x4e,0x69, 0x9cd, 0x997);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E0) void f_0605E1E0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x982;
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    x002_flag_set(0x280);
    x022_say(0x4c,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x4c,0);
    s1st_sound_cmd(0xfb);
    x022_wait(10);
    x022_say(0x4c,0x80);
    x022_actor_set_anim(0x4c,1);
    x022_wait(10);
    s1st_sound_cmd(0x27c);
    x022_wait(0x46);
    x022_actor_set_anim(0x4c,0);
    s1st_sound_cmd(0xfb);
    x022_wait(10);
    x022_say(0x4c,0x80);
    x022_actor_set_anim(0x4c,1);
    x022_wait(10);
    s1st_sound_cmd(0x27c);
    x022_wait(0x46);
  }
  x022_actor_set_anim(0x4c,0);
  s1st_sound_cmd(0xfb);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_say(0x4c,0x80);
  x022_actor_set_anim(0x4c,1);
  x022_wait(10);
  s1st_sound_cmd(0x27c);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E300) void f_0605E300(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_balloon(0x4f,4);
  s1st_sound_cmd(0x243);
  x022_actor_hop(0x4f,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E35C) void f_0605E35C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x201);
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F88C(0x136,0x6062140);
    f_0605F904(0x136);
    iVar1 = f_0605F7F4(0x136);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x202);
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F88C(0x135,0x6062140);
    f_0605F904(0x135);
    iVar1 = f_0605F7F4(0x135);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E45C) void f_0605E45C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x203);
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F88C(0x131,0x6062140);
    f_0605F904(0x131);
    iVar1 = f_0605F7F4(0x131);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E4DC) void f_0605E4DC(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060D50(1,200,0xb90);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E564) void f_0605E564(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060D50(3,200,0xb91);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5F0) void f_0605E5F0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060F74(0x992);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E634) void f_0605E634(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060F74(0x993);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E678) void f_0605E678(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060F74(0x994);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E764) undefined4 f_0605E764(void)
{
  int iVar1;
  
  s1st_task_add(FN(0x0605E06C),0x100);
  iVar1 = x022_actor_get(0x45);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  f_0605EA60((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  f_0605E700(0x4f);
  return 0;
}

ORIG(0x0605E854) void f_0605E854(char param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  int iVar7;
  
  iVar7 = (int)param_1;
  iVar2 = 0;
  puVar4 = (undefined1 *)0x606240c;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  if (7 < iVar7) {
    iVar7 = 1;
  }
  switch(iVar7) {
  case 1:
    (*(volatile u8 *)0x0606240C) = 1;
    f_0605E7B4(1);
    break;
  case 2:
    (*(volatile u8 *)0x0606240D) = 1;
    f_0605E7B4(2);
    break;
  case 3:
    (*(volatile u8 *)0x0606240E) = 1;
    f_0605E7B4(3);
    break;
  case 4:
  case 5:
    (*(volatile u8 *)0x06062414) = 1;
    (*(volatile u8 *)0x06062415) = 1;
    (*(volatile u8 *)0x06062418) = 1;
    (*(volatile u8 *)0x06062419) = 1;
    f_0605E7B4(4);
    break;
  case 6:
  case 7:
    (*(volatile u8 *)0x06062410) = 1;
    (*(volatile u8 *)0x06062411) = 1;
    f_0605E7B4(6);
    break;
  default:
    iVar2 = 0;
    puVar4 = (undefined1 *)0x606240c;
    do {
      *puVar4 = 1;
      iVar2 = iVar2 + 1;
      puVar4 = puVar4 + 1;
    } while (iVar2 < 0x10);
  }
  (*(volatile s16 *)0x06062408) = 4;
  (*(volatile s16 *)0x06062404) = 4;
  (*(volatile s16 *)0x0606240A) = -1;
  (*(volatile s16 *)0x06062406) = -1;
  iVar2 = 0;
  do {
    iVar7 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar7;
      pcVar6 = (char *)(iVar3 + 0x606240c);
      if (*pcVar6 == '\0') {
        cVar5 = -0x24;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06062404)) {
          (*(volatile s16 *)0x06062404) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06062406) < iVar7) {
          (*(volatile s16 *)0x06062406) = (short)iVar7;
        }
        if (iVar2 < (*(volatile s16 *)0x06062408)) {
          (*(volatile s16 *)0x06062408) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x0606240A) < iVar2) {
          (*(volatile s16 *)0x0606240A) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar6 = cVar5;
    } while (iVar7 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x06062404) == 4) {
    (*(volatile s16 *)0x06062408) = 0;
    (*(volatile s16 *)0x06062404) = 0;
    (*(volatile s16 *)0x0606240A) = 0x800;
    (*(volatile s16 *)0x06062406) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06062404) = (*(volatile s16 *)0x06062404) * 0x200;
    (*(volatile s16 *)0x06062406) = ((*(volatile s16 *)0x06062406) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x0606240A);
    (*(volatile s16 *)0x0606240A) = (4 - (*(volatile s16 *)0x06062408)) * 0x200;
    (*(volatile s16 *)0x06062408) = sVar1 * 0x200;
    s1st_0CE84(0x606240c);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_sqrtfx ((s32 (*)())FN1ST(0x0600A6E4))
void f_0605E06C(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int a0;
  
  iVar2 = x022_actor_get(0x4c);
  iVar3 = x022_actor_get(0x14);
  a0 = (*(int *)(iVar2 + 0xc) - *(int *)(iVar3 + 0xc)) >> 8;
  iVar2 = x022_actor_get(0x4c);
  iVar3 = x022_actor_get(0x14);
  iVar3 = (*(int *)(iVar2 + 0x14) - *(int *)(iVar3 + 0x14)) >> 8;
  iVar2 = s1st_slMulFX(a0,a0);
  iVar3 = s1st_slMulFX(iVar3,iVar3);
  iVar2 = s1st_sqrtfx(iVar2 + iVar3);
  if (iVar2 << 8 < (int)0x780000) {
    if ((*(volatile s8 *)0x0606100C) != '\0') {
      return;
    }
    wVar1 = 0x27c;
    (*(volatile s8 *)0x0606100C) = '\x01';
  }
  else {
    if ((*(volatile s8 *)0x0606100C) != '\x01') {
      return;
    }
    (*(volatile s8 *)0x0606100C) = '\0';
    wVar1 = 0xfb;
  }
  s1st_sound_cmd((int)(short)wVar1);
  return;
}

