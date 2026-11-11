/* X1FTIN_A.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x006_45E20 ((s32 (*)())0x06043E50)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E7A4 ((s32 (*)())FN(0x0605E7A4))
#define f_0605E7E4 ((s32 (*)())FN(0x0605E7E4))
#define f_0605EC50 ((s32 (*)())FN(0x0605EC50))
#define f_0605F9E4 ((s32 (*)())FN(0x0605F9E4))
#define f_0605FA7C ((s32 (*)())FN(0x0605FA7C))
#define f_0605FAF4 ((s32 (*)())FN(0x0605FAF4))
#define f_0605FE08 ((s32 (*)())FN(0x0605FE08))
#define f_06060FB0 ((s32 (*)())FN(0x06060FB0))
void f_0605E06C(void);
void f_0605E0C8(void);
undefined4 f_0605E168(void);
undefined4 f_0605E180(void);
void f_0605E1F4(void);
void f_0605E21C(void);
void f_0605E23C(void);
void f_0605E25C(void);
int f_0605E284(void);
int f_0605E2F4(void);
void f_0605E364(void);
void f_0605E490(void);
void f_0605E594(void);
void f_0605E618(void);
void f_0605E69C(void);
void f_0605E720(void);
undefined4 f_0605E854(void);
void f_0605E8C8(undefined1 param_1);
void f_0605EAB4(undefined1 param_1);
void f_06060DC0(int param_1,dword param_2);
void f_06060E78(uint param_1,short param_2,short param_3);
void f_06061064(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06061164(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4d,0x14);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x4d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0C8) void f_0605E0C8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97f;
  x022_say(0x48,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
  }
  x022_say(0x48,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E168) undefined4 f_0605E168(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061164(0x989);
  return uVar1;
}

ORIG(0x0605E180) undefined4 f_0605E180(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061164(0x988);
  return uVar1;
}

ORIG(0x0605E1F4) void f_0605E1F4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060FB0(1,0x339,0x37,0x38,0x96,0xb8f);
  return;
}

ORIG(0x0605E21C) void f_0605E21C(void)
{
  undefined4 uVar1;
  
  f_06061064(2,0x3a3,0x37,0x38,0xffffffff);
  return;
}

ORIG(0x0605E23C) void f_0605E23C(void)
{
  undefined4 uVar1;
  
  f_06061064(3,0x3a2,0x37,0x38,0xffffffff);
  return;
}

ORIG(0x0605E25C) void f_0605E25C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060FB0(4,0x339,0x37,0x38,0x96,0xb8e);
  return;
}

ORIG(0x0605E284) int f_0605E284(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x45,4, 0x993, 0x98a);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2F4) int f_0605E2F4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x46,0x68, 0x9c0, 0x98a);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E364) void f_0605E364(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EBF8));
  f_0605EC50(0xf);
  x022_actor_set_pos(0x14,0x5c00000,0x6700000);
  x022_actor_turn_to(0x14,-0x8000);
  f_0605E7E4();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x022_actor_get(0x54);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x54);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E490) void f_0605E490(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EBF8));
  f_0605EC50(0xe);
  x022_actor_set_pos(0x14,0x3800000,0x6600000);
  x022_actor_turn_to(0x14,-0x8000);
  f_0605E7E4();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E594) void f_0605E594(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FA7C(0x3ae,0x60625dc);
    f_0605FAF4(0x3ae);
    iVar1 = f_0605F9E4(0x3ae);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E618) void f_0605E618(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FA7C(0x3af,0x60625dc);
    f_0605FAF4(0x3af);
    iVar1 = f_0605F9E4(0x3af);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E69C) void f_0605E69C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FA7C(0x3aa,0x60625dc);
    f_0605FAF4(0x3aa);
    iVar1 = f_0605F9E4(0x3aa);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E720) void f_0605E720(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605FA7C(0x3ad,0x60625dc);
    f_0605FAF4(0x3ad);
    iVar1 = f_0605F9E4(0x3ad);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E854) undefined4 f_0605E854(void)
{
  int iVar1;
  
  f_0605EC50((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  x002_cutscene_begin();
  x022_actor_run_script(0x54,0x60611fc);
  iVar1 = x022_actor_get(0x54);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x54);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  f_0605E7A4();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E8C8) void f_0605E8C8(undefined1 param_1)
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
  puVar4 = (undefined1 *)0x6063644;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
    (*(volatile u8 *)0x06063650) = 1;
    f_0605EAB4(1);
    break;
  case 2:
  case 3:
    (*(volatile u8 *)0x0606364C) = 1;
    f_0605EAB4(2);
    break;
  case 4:
  case 5:
  case 6:
    (*(volatile u8 *)0x06063644) = 1;
    f_0605EAB4(4);
    break;
  case 7:
  case 8:
    (*(volatile u8 *)0x06063648) = 1;
    f_0605EAB4(7);
    break;
  case 9:
  case 10:
    (*(volatile u8 *)0x06063649) = 1;
    f_0605EAB4(9);
    break;
  case 0xb:
    (*(volatile u8 *)0x0606364D) = 1;
    (*(volatile u8 *)0x06063651) = 1;
    f_0605EAB4(0xb);
    break;
  case 0xc:
  case 0xd:
  case 0xe:
    (*(volatile u8 *)0x06063645) = 1;
    uVar7 = 0xc;
    goto LAB_0605e994;
  case 0xf:
    (*(volatile u8 *)0x06063646) = 1;
    uVar7 = 0xf;
LAB_0605e994:
    ((s32 (*)())f_0605EAB4)(uVar7);
    x006_light_set_vector(0,0xffe00000,0);
    x006_45E20();
  }
  (*(volatile s16 *)0x06063640) = 4;
  (*(volatile s16 *)0x0606363C) = 4;
  (*(volatile s16 *)0x06063642) = -1;
  (*(volatile s16 *)0x0606363E) = -1;
  iVar2 = 0;
  do {
    iVar8 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar8;
      pcVar6 = (char *)(iVar3 + 0x6063644);
      if (*pcVar6 == '\0') {
        cVar5 = -0x24;
      }
      else {
        if (iVar8 < (*(volatile s16 *)0x0606363C)) {
          (*(volatile s16 *)0x0606363C) = (short)iVar8;
        }
        if ((short)(*(volatile s16 *)0x0606363E) < iVar8) {
          (*(volatile s16 *)0x0606363E) = (short)iVar8;
        }
        if (iVar2 < (*(volatile s16 *)0x06063640)) {
          (*(volatile s16 *)0x06063640) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x06063642) < iVar2) {
          (*(volatile s16 *)0x06063642) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar6 = cVar5;
    } while (iVar8 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x0606363C) == 4) {
    (*(volatile s16 *)0x06063640) = 0;
    (*(volatile s16 *)0x0606363C) = 0;
    (*(volatile s16 *)0x06063642) = 0x800;
    (*(volatile s16 *)0x0606363E) = 0x800;
  }
  else {
    (*(volatile s16 *)0x0606363C) = (*(volatile s16 *)0x0606363C) * 0x200;
    (*(volatile s16 *)0x0606363E) = ((*(volatile s16 *)0x0606363E) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06063642);
    (*(volatile s16 *)0x06063642) = (4 - (*(volatile s16 *)0x06063640)) * 0x200;
    (*(volatile s16 *)0x06063640) = sVar1 * 0x200;
    s1st_0CE84(0x6063644);
  }
  return;
}

ORIG(0x0605EAB4) void f_0605EAB4(undefined1 param_1)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  x002_cutscene_begin();
  iVar2 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x606198c));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x1d);
  switch(param_1) {
  case 1:
    piVar3 = (int *)0x606198c;
    break;
  case 2:
  case 3:
    piVar3 = (int *)0x6061994;
    break;
  case 4:
  case 5:
  case 6:
    piVar3 = (int *)0x606199c;
    break;
  case 7:
  case 8:
    piVar3 = (int *)0x60619a4;
    break;
  case 9:
  case 10:
    piVar3 = (int *)0x60619ac;
    break;
  case 0xb:
    iVar2 = 10;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x606198c));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 0x10);
    goto switchD_0605eafa_caseD_e;
  case 0xc:
  case 0xd:
    iVar2 = 0x10;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x606198c));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 0x17);
  default:
    goto switchD_0605eafa_caseD_e;
  case 0xf:
    iVar2 = 0x17;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x606198c));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 0x1d);
    goto switchD_0605eafa_caseD_e;
  }
  iVar2 = x022_actor_get(*piVar3);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(piVar3[1]);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
switchD_0605eafa_caseD_e:
  x002_cutscene_end();
  return;
}

ORIG(0x06060DC0) void f_06060DC0(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa41;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x06060E78) void f_06060E78(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa40,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa3f,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06061064) void f_06061064(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa41;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06061AB4) = 0;
  s1st_task_add(FN(0x0605FE84),0x100);
  (*(volatile u32 *)0x060628E0) = param_2;
  (*(volatile u32 *)0x060628E4) = param_3;
  (*(volatile u32 *)0x060628E8) = param_4;
  f_0605FE08(0x60628e0);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x060628E4) = param_4;
  (*(volatile u32 *)0x060628E8) = param_3;
  f_0605FE08(0x60628e0);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FE84));
  return;
}

ORIG(0x06061164) int f_06061164(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60628f4) + 0xa3f;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

