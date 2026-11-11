/* X1JOUSAI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FA44 ((s32 (*)())FN(0x0605FA44))
#define f_0605FABC ((s32 (*)())FN(0x0605FABC))
void f_0605E0AC(void);
void f_0605E130(void);
void f_0605E1FC(void);
void f_0605E2B4(void);
void f_0605E36C(void);
void f_0605E424(void);
void f_0605E4DC(void);
void f_0605E594(void);
void f_0605E64C(void);
void f_0605E704(void);
void f_0605E7BC(void);
undefined4 f_0605E87C(void);
void f_0605E8DC(void);
int f_0605E978(void);
undefined4 f_0605EBDC(void);
void f_0605FF34(void);

ORIG(0x0605E0AC) void f_0605E0AC(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    x022_wait(1);
  }
  (*(volatile u16 *)0x060214AC) = 0;
  while ((*(volatile u16 *)0x060214AC) == 0) {
    x022_wait(1);
  }
  x003_windows_close_all();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E130) void f_0605E130(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x298,0x60607a8);
  f_0605FA44(0x299,0x60607cc);
  f_0605FABC(0x299);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2b00000,0x4a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1FC) void f_0605E1FC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x287,0x60607a8);
  f_0605FABC(0x287);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4a00000,0x4800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2B4) void f_0605E2B4(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x286,0x60607a8);
  f_0605FABC(0x286);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5b00000,0x4500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E36C) void f_0605E36C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x2b9,0x60607a8);
  f_0605FABC(0x2b9);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1d00000,0x3f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E424) void f_0605E424(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x256,0x60607a8);
  f_0605FABC(0x256);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2f00000,0x3300000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4DC) void f_0605E4DC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x208,0x60607a8);
  f_0605FABC(0x208);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x2f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E594) void f_0605E594(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x24a,0x60607a8);
  f_0605FABC(0x24a);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2600000,0x2a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E64C) void f_0605E64C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x26e,0x60607a8);
  f_0605FABC(0x26e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5400000,0x2800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E704) void f_0605E704(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x20b,0x60607a8);
  f_0605FABC(0x20b);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3800000,0x2300000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7BC) void f_0605E7BC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xf);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FA44(0x1fa,0x60607a8);
  f_0605FABC(0x1fa);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x2300000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E87C) undefined4 f_0605E87C(void)
{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  
  iVar1 = x002_flag_test(0x281);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_actors_face_each_other(0x47,0);
    (*(volatile u32 *)0x06023B04) = 0x970;
    x022_say(0x47,0x80);
    pcVar3 = (code *)0x602a33c;
  }
  else {
    pcVar3 = (code *)FN(0x0605E8DC);
  }
  uVar2 = (*pcVar3)();
  return uVar2;
}

ORIG(0x0605E8DC) void f_0605E8DC(void)
{
  x002_cutscene_begin();
  x022_actors_face_each_other(0x47,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(4);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x971;
  x022_say(0x47,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    x022_wait(1);
  }
  (*(volatile u16 *)0x060214AC) = 0;
  while ((*(volatile u16 *)0x060214AC) == 0) {
    x022_wait(1);
  }
  x003_windows_close_all();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E978) int f_0605E978(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_wait(2);
    x022_actor_set_anim(0x47,2);
    x022_actor_walk_to(0x47,0x4500000,0x2b00000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4700000,0x2b00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_wait_move(0x47);
    x022_wait(2);
    x022_actors_face_each_other(0,0x47);
    x022_wait(0x3c);
    iVar1 = x022_actor_get(0x47);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x47);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    s1st_sound_cmd(0x22f);
    x022_actor_run_script(0x47,0x60607f0);
    x022_actor_wait_script(0x47);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_boing(0,2);
    x022_wait(0x1e);
    iVar1 = x022_actor_get(0xe);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0xe);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    x022_actor_set_pos(0xe,0x4200000,0x2b00000);
    iVar1 = x022_actor_get(0xe);
    *(undefined4 *)(iVar1 + 0x50) = 0;
    s1st_sound_cmd(0x22f);
    x022_actor_run_script(0xe,0x6060850);
    x022_actor_wait_script(0xe);
    x022_actor_boing(0,2);
    x022_wait(0x1e);
    x022_actor_boing(0xe,2);
    x022_actor_turn_to(0xe,0x4000);
    x022_wait(0x1e);
    s1st_sound_cmd(0x22f);
    x022_actor_run_script(0xe,0x60608c4);
    x022_actor_wait_script(0xe);
    x022_wait(0xf);
    s1st_sound_cmd(0x22f);
    x022_actor_run_script(0xe,0x6060938);
    iVar1 = x022_actor_get(0);
    *(dword *)(iVar1 + 0x20) = 0xe000;
    x022_actor_boing(0,2);
    x022_actor_wait_script(0xe);
    x022_wait(0xf);
    s1st_sound_cmd(0x22f);
    x022_actor_run_script(0xe,0x606097c);
    iVar1 = x022_actor_get(0);
    *(dword *)(iVar1 + 0x20) = 0xc000;
    x022_actor_boing(0,2);
    x022_actor_wait_script(0xe);
    x022_wait(0xf);
    s1st_sound_cmd(0x22f);
    x022_actor_run_script(0xe,0x60609c0);
    iVar1 = x022_actor_get(0);
    *(dword *)(iVar1 + 0x20) = 0x8000;
    x022_actor_boing(0,2);
    x022_actor_wait_script(0xe);
    x022_wait(0x2d);
    iVar1 = x022_actor_get(0);
    *(dword *)(iVar1 + 0x20) = 0x10000;
    x022_actor_boing(0,2);
    x022_wait(0xf);
    x002_flag_set(0x280);
    s1st_task_remove(FN(0x0605EC0C));
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605EBDC) undefined4 f_0605EBDC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    s1st_task_add(FN(0x0605EC0C),0x100);
  }
  return 0;
}

ORIG(0x0605FF34) void f_0605FF34(void)
{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar5 = 0;
  do {
    uVar7 = 0;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar6 = ((int)uVar1 >> 2) + 9;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = ((int)uVar1 >> 2) + 2;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        iVar2 = (uVar7 & 1) + 5;
LAB_06060058:
        uVar1 = iVar4 + iVar2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar3 = (ushort)((uVar6 & 0x1f) << 10) | (ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else if (iVar5 == 1) {
        uVar1 = uVar7 - 0x40;
        uVar3 = 0;
        if ((-1 < (int)uVar1) && ((uVar1 & 8) != 0)) {
          iVar4 = (int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1;
          uVar6 = iVar4 + 0x15;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          iVar2 = iVar4 + 0x10;
          if (0x1f < iVar2) {
            iVar2 = 0x1f;
          }
          uVar3 = (ushort)iVar2;
          iVar2 = (uVar1 & 1) + 0x13;
          goto LAB_06060058;
        }
      }
      else {
        uVar3 = 0xffff;
        if ((uVar7 + 10 & 0x20) == 0) {
          uVar3 = 0;
        }
      }
      *(ushort *)(iVar5 * 0x100 + 0x6061a1cU + uVar7 * 2) = uVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 0x80);
    iVar5 = iVar5 + 1;
    if (2 < iVar5) {
      return;
    }
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define FUN_0600ff80 ((s32 (*)())FN1ST(0x0600FF80))
void f_0605EC0C(void);
void f_0605ECA0(int param_1,int *param_2);
void f_0606042C(undefined4 param_1,int param_2);

ORIG(0x0605EC0C) void f_0605EC0C(void)
{
  volatile int pos[2];   /* the original's 8-byte frame */
  int iVar1;
  
  iVar1 = x022_actor_get(0x47);
  f_0605ECA0(iVar1,(int *)pos);
  if ((pos[0] == 0x24) && (pos[1] == 0x1f)) {
    *(*(u32 *volatile *)0x0602A06C) = 0xfe;
  }
  else {
    if ((pos[0] != (*(volatile u32 *)0x060619A0)) || (pos[1] != (*(volatile u32 *)0x060619A4))) {
      if ((*(volatile s32 *)0x06060E18) < 3) {
        (*(volatile s32 *)0x06060E18) = (*(volatile s32 *)0x06060E18) + 1;
      }
      else {
        x002_flag_set(0x281);
        *(*(u32 *volatile *)0x0602A06C) = 0xff;
        (*(volatile s32 *)0x06060E18) = 0;
      }
    }
    (*(volatile u32 *)0x060619A4) = pos[1];
    (*(volatile u32 *)0x060619A0) = pos[0];
  }
  return;
}

ORIG(0x0605ECA0) void f_0605ECA0(int param_1,int *param_2)
{
  param_2[0] = *(int *)(param_1 + 0xc) / 0x200000 + 2;
  param_2[1] = 0x34 - *(int *)(param_1 + 0x14) / 0x200000;
  return;
}

ORIG(0x0606042C) void f_0606042C(undefined4 param_1,int param_2)
{
  /* funcdiff: --nargs 0600FF80=1 */  /* the SR-mask setter reads r4 only */
  volatile u32 *t = (volatile u32 *)0x0606401C;
  int iVar2;

  FUN_0600ff80(0xf);
  iVar2 = param_2 % 0x18;
  t[0] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064154)));
  t[1] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064164))) + iVar2 * 0x30;
  t[2] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064164))) + iVar2 * 0x30;
  t[3] = (0x18 - iVar2) * 0x18;
  t[4] = 0;
  t[6] = (0x17 - iVar2) * 0x30 + s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064154)));
  t[7] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064164)));
  t[8] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064164)));
  t[9] = iVar2 * 0x18;
  t[10] = 0;
  iVar2 = (param_2 / 4) % 0x18;
  t[12] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064164)));
  t[13] = s1st_tex_addr(0x56) + iVar2 * 0x30;
  t[14] = s1st_tex_addr(0x53) + iVar2 * 0x30;
  t[15] = (0x18 - iVar2) * 0x18;
  t[16] = 2;
  t[18] = (0x17 - iVar2) * 0x30 + s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064164)));
  t[19] = s1st_tex_addr(0x56);
  t[20] = s1st_tex_addr(0x53);
  t[21] = iVar2 * 0x18;
  t[22] = 2;
  t[24] = s1st_tex_addr(0x55);
  t[25] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06064158)));
  t[26] = s1st_tex_addr(0x52);
  t[27] = 0x300;
  t[28] = 1;
  t[30] = s1st_tex_addr(0x57);
  t[31] = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606415A)));
  t[32] = s1st_tex_addr(0x54);
  t[33] = 0x400;
  t[34] = 1;
  FUN_0600ff80(0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
void f_0606061C(void);

ORIG(0x0606061C) void f_0606061C(void)
{
  /* funcdiff: --stub 060600C8=0 --nargs 060600C8=2 --stub-captured */  /* the job callback 060600C8 (merged C in lib_scnpipe_s1) reads a pointer field as a byte (u8 at 6061824+14) and writes through 6; stubbed so this function's own calls are compared */
  uint uVar1;
  int iVar2;
  int iVar3;
  
  s1st_dsp_job_new(0x11,0x60617fc,FN(0x060600C8),1);
  iVar3 = 1;
  iVar2 = 0x28;
  do {
    s1st_dsp_job_chain(0x11,iVar2 + 0x60617fc,FN(0x060600C8));
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x28;
  } while (iVar3 < 3);
  uVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06064154) = (undefined2)uVar1;
  (*(volatile u32 *)0x060618A4) = s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x18,0x18,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x6061874,0);
  (*(volatile u32 *)0x060618E0) = s1st_tex_addr(0x58);
  s1st_dsp_job_chain(0x22,0x60618b0,0);
  uVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06064158) = (undefined2)uVar1;
  (*(volatile u32 *)0x0606191C) = s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x30,0x10,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x60618ec,0);
  uVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x0606415A) = (undefined2)uVar1;
  (*(volatile u32 *)0x06061958) = s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x20,0x20,1,0,0x10);
  s1st_dsp_job_chain(0x22,0x6061928,0);
  (*(volatile u32 *)0x06061994) = s1st_tex_addr(0x4a);
  s1st_dsp_job_chain(0x22,0x6061964,0);
  iVar2 = 1;
  uVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)0x06064164) = (undefined2)uVar1;
  s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x18,0x18,1,0,0x10);
  s1st_dsp_job_chain(0x33,0x606401c,FN(0x0606042C));
  (*(volatile u32 *)0x06064030) = 0;
  iVar3 = 0x18;
  do {
    s1st_dsp_job_chain(0x33,iVar3 + 0x606401c,0);
    *(undefined4 *)(((u8 *)0x06064030) + iVar3) = 0;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x18;
  } while (iVar2 < 6);
  f_0605FF34();
  asm volatile("");
  return;
}

