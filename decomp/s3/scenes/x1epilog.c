/* X1EPILOG.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "widescreen.h"    /* the PC's widescreen (W2): side bars (WIDE_BARS) */
#define f_0605E06C sc_epilog_0605E06C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E130 sc_epilog_0605E130   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E144 sc_epilog_0605E144   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E178 sc_epilog_0605E178   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E2A4 sc_epilog_0605E2A4   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E418 sc_epilog_0605E418   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E4E8 sc_epilog_0605E4E8   /* lib_xdisc.c (tools/decomp/scene_promote.py) */
#define f_0605E85C sc_epilog_0605E85C   /* lib_xdisc.c (tools/decomp/scene_promote.py) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_load_at ((s32 (*)())FN1ST(0x06012510))
void f_0605E06C(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5, int param_6,ushort param_7);
void f_0605E130(int param_1,int param_2);
void f_0605E144(void);
void f_0605E328(void);
void f_0605E418(void);
void f_0605E480(void);
void f_0605E4E8(void);




ORIG(0x0605E328) void f_0605E328(void)
{
  (*(volatile u32 *)0x0605FFEC) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0605FFE0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0605FFEC),0x140,0xe0,1,0,0x40);
  (*(volatile u32 *)0x0605FFE8) = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0605FFF0) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x0605FFE8),0x140,0xe0,1,0,0x40);
  if ((*(volatile u32 *)0x0605FFE0) == 0) {
    s1st_debug_print(0x605e314,10,0xb);
  }
  else {
    s1st_load_at(0xc1,(*(volatile u32 *)0x0605FFE0),0,0x46000);
  }
  (*(volatile u32 *)0x0605FFE4) = 0;
  f_0605E06C(0x605ff4c,0,0,0x140,0xe0,(*(volatile u32 *)0x0605FFE0),0);
  s1st_task_add(FN(0x0605E144),0x100);
  return;
}


ORIG(0x0605E480) void f_0605E480(void)
{
  int iVar1;
  
  s1st_set_sys_byte(-7,0x1f);
  iVar1 = 0;
  f_0605E130(0x605ff4c,(*(volatile u32 *)0x0605FFF0));
  (*(volatile u32 *)0x0605FFE4) = 1;
  s1st_wait_frames(1);
  do {
    s1st_set_sys_byte(-7,0x1fU - iVar1 & 0xffff);
    s1st_wait_frames(2);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  return;
}


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CB1C ((s32 (*)())FN1ST(0x0600CB1C))
#define s1st_CB28 ((s32 (*)())FN1ST(0x0600CB28))
void f_0605E178(int param_1,int param_2,int param_3,int param_4);


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E2A4(int param_1,int param_2,int param_3,int param_4);


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define f_0605F230 ((s32 (*)())FN(0x0605F230))
#define f_0605F2B0 ((s32 (*)())FN(0x0605F2B0))
void f_0605E85C(void);


/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_E580 ((s32 (*)())FN1ST(0x0600E580))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
undefined4 f_0605E594(void);

ORIG(0x0605E594) undefined4 f_0605E594(void)
{
  int iVar1;
  
  s1st_wait_frames(1);
  s1st_callbacks_reset();
  s1st_wait_frames(1);
  s1st_file_load(0xc1,0);
  x022_wait(0x96);
  s1st_DEC0(1);
  s1st_DEC0(0x10);
  s1st_09D0C(1,2);
  s1st_09D0C(5,0);
  s1st_CD5C(0);
  s1st_09D0C(-7,2);
  s1st_09D0C(-5,1);
  s1st_09D0C(-6,2);
  s1st_E580(0,2,s1st_09D0C,s1st_09D0C);
  s1st_E590(0x53);
  s1st_09D0C(0,0);
  s1st_A234(0,0);
  WIDE_BARS(1);   /* the PC's widescreen (W2): the epilogue's 320 x 224 pictures (VDP1, file 0xC1): black side bars */
  s1st_task_add(FN(0x0605E52C),0x100);
  s1st_task_add(FN(0x0605E2A4),0);
  x002_cutscene_begin();
  x002_flag_set(0x10f);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  f_0605E328();
  x022_wait(0x96);
  s1st_sound_cmd(0xf2);
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x4e);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E480();
  (*(code *)0x60c0100)(0x1c0,0x27,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x59);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0x52,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x32);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E480();
  x022_wait(0x3c);
  f_0605E4E8();
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0x6f,s1st_sound_cmd,x022_wait);
  (*(code *)0x60c0118)();
  (*(code *)0x60c0100)(0x1c0,0xc6,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(100);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E480();
  (*(code *)0x60c0100)(0x1c0,0xf5,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0xa7);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  f_0605E418();
  (*(code *)0x60c0100)(0x1c0,0x13c,s1st_sound_cmd,x022_wait);
  s1st_wait_frames(0x111);
  x022_wait(0x1e);
  s1st_sound_cmd(0xf3);
  f_0605E4E8();
  (*(code *)0x60c0118)();
  x022_wait(0x5a);
  (*(volatile u32 *)0x0605FB60) = 0xffffffff;
  x022_wait(0x3c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  x002_flag_clear(0x10f);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  s1st_callbacks_reset();
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0;
  *(undefined2 *)(iVar1 + 0x12) = 1;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  s1st_09D0C(0,4);
  s1st_CB28(1,0);
  WIDE_BARS(0);
  return 0;
}

