/* X1GLRM01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "blacksmith.h"   /* OPT_BLACKSMITH: BS_BACK_OF (the Gamble from behind the counter) */
#define f_0605EED0 sc_glrm01_0605EED0   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F27C ((s32 (*)())FN(0x0605F27C))
#define f_060608C0 ((s32 (*)())FN(0x060608C0))
#define f_06060AE4 ((s32 (*)())FN(0x06060AE4))
undefined4 f_0605E084(void);
undefined4 f_0605E0F8(void);
undefined4 f_0605E128(void);
void f_0605E24C(void);
void f_0605E2DC(void);
void f_0605E3E0(void);
void f_0605E4DC(void);
void f_0605E5E0(void);
void f_0605E6DC(void);
void f_0605E7D4(void);
void f_0605E8CC(void);
void f_0605E9CC(void);
void f_0605EAD4(void);
void f_0605EBD0(void);
void f_0605ECD0(void);
void f_0605EDD4(void);
undefined4 f_0605EED0(void);
void f_0605EEF0(undefined1 param_1);
void f_0605F100(undefined1 param_1);

ORIG(0x0605E084) undefined4 f_0605E084(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060AE4(0x9ba);
  return uVar1;
}

ORIG(0x0605E0F8) undefined4 f_0605E0F8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060608C0(2,600,0xf8f);
  return uVar1;
}

ORIG(0x0605E128) undefined4 f_0605E128(void)
{
  undefined4 uVar1;
  
  uVar1 = f_060608C0(4,700,0xf90);
  return uVar1;
}

ORIG(0x0605E24C) void f_0605E24C(void)
{
  s32 bs_arg = BS_BACK_OF(0x4000);   /* the Blacksmith mod: spoken to from behind the counter */
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load_wait(0x1dc,0x6078000);
  x022_actor_turn_toward(0x48,7);
  x022_face_load(0x118);
  x022_portrait_open_face(0x118,0x2a,0x34,1,0x880);
  s1st_load_wait();
  x027_blacksmith(0x984 | bs_arg);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2DC) void f_0605E2DC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(2);
  x022_actor_set_pos(7,0x1600000,0x6d00000);
  x022_actor_turn_to(7,0);
  x022_wait(6);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3E0) void f_0605E3E0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(1);
  x022_actor_set_pos(7,0x5100000,0x6800000);
  x022_actor_turn_to(7,-0x4000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4DC) void f_0605E4DC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(6);
  x022_actor_set_pos(7,0x3600000,0x4f00000);
  x022_actor_turn_to(7,0);
  x022_wait(6);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5E0) void f_0605E5E0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(4);
  x022_actor_set_pos(7,0x6f00000,0x4a00000);
  x022_actor_turn_to(7,-0x4000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6DC) void f_0605E6DC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(8);
  x022_actor_set_pos(7,0xe00000,0x2900000);
  x022_actor_turn_to(7,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D4) void f_0605E7D4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(0xb);
  x022_actor_set_pos(7,0x3200000,0x900000);
  x022_actor_turn_to(7,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8CC) void f_0605E8CC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(4);
  x022_actor_set_pos(7,0x7200000,0x5a00000);
  x022_actor_turn_to(7,-0x8000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9CC) void f_0605E9CC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(0xd);
  x022_actor_set_pos(7,0x4900000,0x2a00000);
  x022_actor_turn_to(7,0x4000);
  x022_wait(6);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAD4) void f_0605EAD4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(0xb);
  x022_actor_set_pos(7,0x2600000,0x1100000);
  x022_actor_turn_to(7,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBD0) void f_0605EBD0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(8);
  x022_actor_set_pos(7,0xe00000,0x3700000);
  x022_actor_turn_to(7,-0x8000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECD0) void f_0605ECD0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(0x11);
  x022_actor_set_pos(7,0x2600000,0x6d00000);
  x022_actor_turn_to(7,0);
  x022_wait(6);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EDD4) void f_0605EDD4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F224));
  f_0605F27C(0x10);
  x022_actor_set_pos(7,0xf00000,0xa00000);
  x022_actor_turn_to(7,0x4000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}


ORIG(0x0605EEF0) void f_0605EEF0(undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x6063680;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
    (*(volatile u8 *)0x06063682) = 1;
    uVar7 = 1;
    break;
  case 2:
  case 3:
    (*(volatile u8 *)0x06063680) = 1;
    uVar7 = 2;
    break;
  case 4:
  case 5:
    (*(volatile u8 *)0x06063683) = 1;
    (*(volatile u8 *)0x06063687) = 1;
    uVar7 = 4;
    break;
  case 6:
  case 7:
    (*(volatile u8 *)0x06063684) = 1;
    (*(volatile u8 *)0x06063685) = 1;
    uVar7 = 6;
    break;
  case 8:
  case 9:
    (*(volatile u8 *)0x06063688) = 1;
    uVar7 = 8;
    break;
  case 10:
    (*(volatile u8 *)0x06063686) = 1;
    uVar7 = 10;
    break;
  case 0xb:
  case 0xc:
    (*(volatile u8 *)0x0606368D) = 1;
    uVar7 = 0xb;
    break;
  case 0xd:
  case 0xe:
    (*(volatile u8 *)0x0606368A) = 1;
    (*(volatile u8 *)0x0606368E) = 1;
    uVar7 = 0xd;
    break;
  case 0xf:
    (*(volatile u8 *)0x0606368F) = 1;
    uVar7 = 0xf;
    break;
  case 0x10:
    (*(volatile u8 *)0x0606368C) = 1;
    uVar7 = 0x10;
    break;
  case 0x11:
  case 0x12:
    (*(volatile u8 *)0x06063681) = 1;
    uVar7 = 0x11;
    break;
  case 0x13:
    (*(volatile u8 *)0x06063689) = 1;
    uVar7 = 0x13;
    break;
  default:
    goto switchD_0605ef1e_default;
  }
  f_0605F100(uVar7);
switchD_0605ef1e_default:
  (*(volatile u16 *)0x0606367C) = 4;
  (*(volatile u16 *)0x06063678) = 4;
  (*(volatile u16 *)0x0606367E) = -1;
  (*(volatile u16 *)0x0606367A) = -1;
  iVar2 = 0;
  do {
    iVar8 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar8;
      pcVar6 = (char *)(iVar3 + 0x6063680);
      if (*pcVar6 == '\0') {
        cVar5 = -0x14;
      }
      else {
        if (iVar8 < (*(volatile s16 *)0x06063678)) {
          (*(volatile u16 *)0x06063678) = (short)iVar8;
        }
        if ((short)(*(volatile u16 *)0x0606367A) < iVar8) {
          (*(volatile u16 *)0x0606367A) = (short)iVar8;
        }
        if (iVar2 < (*(volatile s16 *)0x0606367C)) {
          (*(volatile u16 *)0x0606367C) = (short)iVar2;
        }
        if ((short)(*(volatile u16 *)0x0606367E) < iVar2) {
          (*(volatile u16 *)0x0606367E) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar6 = cVar5;
    } while (iVar8 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile u16 *)0x06063678) == 4) {
    (*(volatile u16 *)0x0606367C) = 0;
    (*(volatile u16 *)0x06063678) = 0;
    (*(volatile u16 *)0x0606367E) = 0x800;
    (*(volatile u16 *)0x0606367A) = 0x800;
  }
  else {
    (*(volatile u16 *)0x06063678) = (*(volatile u16 *)0x06063678) * 0x200;
    (*(volatile u16 *)0x0606367A) = ((*(volatile u16 *)0x0606367A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)0x0606367E);
    (*(volatile u16 *)0x0606367E) = (4 - (*(volatile u16 *)0x0606367C)) * 0x200;
    (*(volatile u16 *)0x0606367C) = sVar1 * 0x200;
    s1st_0CE84(0x6063680);
  }
  return;
}

ORIG(0x0605F100) void f_0605F100(undefined1 param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  x002_cutscene_begin();
  iVar3 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar3 * 4 + 0x6062740));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0xc);
  switch(param_1) {
  case 2:
  case 3:
    piVar2 = (int *)0x6062764;
    break;
  default:
    goto switchD_0605f146_caseD_4;
  case 6:
  case 7:
    piVar2 = (int *)0x6062768;
    break;
  case 10:
    piVar2 = (int *)0x606276c;
    break;
  case 0xb:
  case 0xc:
    piVar2 = (int *)0x6062744;
    break;
  case 0xd:
  case 0xe:
    piVar2 = (int *)0x6062740;
    break;
  case 0xf:
    iVar3 = x022_actor_get((*(volatile u32 *)0x06062748));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = (*(volatile u32 *)0x0606274C);
    goto LAB_0605f1ba;
  case 0x10:
    piVar2 = (int *)0x6062750;
    break;
  case 0x11:
  case 0x12:
    piVar2 = (int *)0x6062754;
    break;
  case 0x13:
    iVar3 = x022_actor_get((*(volatile u32 *)0x06062758));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = x022_actor_get((*(volatile u32 *)0x0606275C));
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = (*(volatile u32 *)0x06062760);
LAB_0605f1ba:
    iVar3 = x022_actor_get(iVar3);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    goto switchD_0605f146_caseD_4;
  }
  iVar3 = x022_actor_get(*piVar2);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
switchD_0605f146_caseD_4:
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E16C(void);

ORIG(0x0605E16C) int f_0605E16C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_set_class(0x46,5,0x9c6,0x9bd);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E1DC(void);

ORIG(0x0605E1DC) int f_0605E1DC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_level_to(0x47,0x69,0x9f3,0x9bd);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

