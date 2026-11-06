/* X1BTL199.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_job_chain ((s32 (*)())0x060152A0)
#define s1st_dsp_job_new ((s32 (*)())0x06015174)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define s1st_tex_addr ((s32 (*)())0x06013BEC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605F384 ((s32 (*)())0x0605F384)
#define f_0605F404 ((s32 (*)())0x0605F404)
#define f_0605F7AC ((s32 (*)())0x0605F7AC)
undefined4 f_0605E258(void);
undefined4 f_0605E54C(void);
undefined4 f_0605E740(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E9E4(void);
void f_0605FF94(void);

ORIG(0x0605E258) undefined4 f_0605E258(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int iVar4;
  dword a2;
  undefined2 *a3;
  int a3_00;
  int unaff_r14;
  int in_pr;
  
  x007_map_reset();
  dVar3 = 0x2d0000;
  x012_range_from_cost(0x6060514,0x2d0000);
  dVar2 = 0x60604b4;
  x022_cutscene_start(0x060604B4);
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar1 = x012_occ_build(dVar2,dVar3);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  dVar3 = 0x2500000;
  dVar2 = dVar3;
  x012_ai_return_home_ex(0x1b00000,0xc00000,0x2500000,0,in_pr,unaff_r14);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_ai_follow_order(0x10000,0x10000,dVar2,(int)a3,in_pr);
  a3_00 = 1;
  iVar4 = 0;
  x012_ai_return_home_ex(0x1b00000,0,0x2500000,1,in_pr,unaff_r14);
  x012_occ_clear();
  iVar1 = 0xa0;
  x012_cost_fill(0xa0,iVar4,dVar3,a3_00,in_pr,unaff_r14);
  x012_unit_move_range(iVar1,iVar4,dVar3);
  iVar4 = 0x80;
  x012_e19(1,0x80,dVar3,a3_00);
  iVar1 = 1;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x012_ai_strategy_magic(0,1,dVar3,a3_00,in_pr,unaff_r14);
  x012_occ_clear();
  x012_cost_fill(0x80,iVar1,dVar3,a3_00,in_pr,unaff_r14);
  x012_e36(0,2);
  a2 = 0x700000;
  dVar3 = 0xf00000;
  dVar2 = dVar3;
  x012_AI(0,0xf00000,0x700000,a3_00,in_pr);
  x012_cost_fill(10,dVar2,a2,a3_00,in_pr,unaff_r14);
  x012_e36(0x3d,2);
  dVar2 = 0x300000;
  x012_AI(0x3d,0xf00000,0x300000,a3_00,in_pr);
  x012_cost_fill(10,dVar3,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(1,2);
  dVar2 = 0x900000;
  x012_AI(1,0xd00000,0x900000,a3_00,in_pr);
  x012_unit_slot_flags(0);
  iVar1 = 0x1000;
  x012_unit_slot_param(0);
  x012_unit_slot_flags(0x3d);
  x012_unit_slot_param(0x3d);
  x012_unit_slot_flags(1);
  x012_unit_slot_param(1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_occ_clear();
  x012_cost_fill(0x3c,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_e19(1,0x80,dVar2,a3_00);
  x012_cost_fill(0x1e,iVar4,dVar2,a3_00,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0,1);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(0x1e,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_e19(0x3d,0x80,dVar2,a3_00);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(0x1e,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0,3);
  x012_cost_fill(0x1e,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(1,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  (*(code *)0x2431250)(0x153,0);
  x002_scene_load_files(1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  s1st_hook_reset();
  s1st_task_off();
  s1st_callbacks_reset();
  x002_scene_load_files(2);
  iVar1 = x002_flag_test(0x131);
  if (iVar1 != 0) {
    x002_scene_load_files(0xc);
  }
  s1st_dsp_release();
  s1st_load_wait();
  return 0;
}

ORIG(0x0605E54C) undefined4 f_0605E54C(void)
{
  int iVar1;
  dword dVar2;
  dword a2;
  undefined2 *a3;
  int a1;
  dword a1_00;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  (*(code *)0x2431250)(0x15c,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost(0x6060514,0x2d0000);
  x022_cutscene_start(0x06060520);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar2 = 0x6023af0;
  (*(volatile u32 *)0x06023B04) = 0x988;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_unit_slot_param(1);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(1,0x80,dVar2,(int)a3);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_monster(0,0x3d,dVar2,(int)a3,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = a1;
  x012_e19(1,0x80,dVar2,(int)a3);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  iVar1 = a1;
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_e36(0x3d,2);
  dVar2 = 0x1100000;
  x012_AI(0x3d,0x3500000,0x1100000,(int)a3,in_pr);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_unit_set_trigger_mask(0x3d,0);
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  x012_cost_fill(0x1e,a1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_e36(0,2);
  a2 = 0x1300000;
  a1_00 = 0x4100000;
  dVar2 = a1_00;
  x012_AI(0,0x4100000,0x1300000,(int)a3,in_pr);
  x012_cost_fill(10,dVar2,a2,(int)a3,in_pr,unaff_r14);
  x012_e36(1,2);
  dVar2 = 0x1500000;
  x012_AI(1,0x4100000,0x1500000,(int)a3,in_pr);
  x012_cost_fill(10,a1_00,dVar2,(int)a3,in_pr,unaff_r14);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x4100000,0x1100000,(int)a3,in_pr);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E740) undefined4 f_0605E740(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98c;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9E4) void f_0605E9E4(void)
{
  int iVar1;
  
  (*(byte *volatile *)0x0606576C) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x0606576C) & 2) == 0) {
    (*(volatile u32 *)0x06065768) = 0x29210c;
    (*(volatile u16 *)0x06065764) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06065768) = 0x60a000c;
    (*(volatile u16 *)0x06065764) = (*(volatile s16 *)0x060A0008);
  }
  f_0605F384();
  f_0605F404(0x6062240);
  iVar1 = 0;
  do {
    *(undefined1 *)(iVar1 + 0x60b9000) = 0xff;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1000);
  return;
}

ORIG(0x0605FF94) void f_0605FF94(void)
{
  int iVar1;
  dword a1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  a1 = 0x60622cc;
  iVar2 = 0;
  do {
    s1st_dsp_job_new(0x11,iVar2 + 0x6062254,0x605f918,1);
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar3 * 2 + 0x6062484)));
    *(int *)(a1 + 0x30) = iVar1;
    s1st_dsp_job_new(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x28;
  } while (iVar3 < 2);
  (*(volatile u32 *)0x0606471C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062484)));
  (*(volatile u32 *)0x06064720) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x06064724) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x0606472C) = 0;
  (*(volatile u32 *)0x06064730) = 0;
  (*(volatile u32 *)0x06064728) = 0x400;
  (*(volatile u32 *)0x06064734) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062484)));
  (*(volatile u32 *)0x06064734) = (*(volatile u32 *)0x06064734) + 0x7c0;
  (*(volatile u32 *)0x06064738) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x0606473C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x06064740) = 0;
  (*(volatile u32 *)0x06064744) = 0;
  (*(volatile u32 *)0x06064748) = 0;
  (*(volatile u32 *)0x0606474C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062486)));
  (*(volatile u32 *)0x06064750) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x06064754) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
  (*(volatile u32 *)0x06064758) = 0x400;
  (*(volatile u32 *)0x0606475C) = 3;
  (*(volatile u32 *)0x06064760) = 0;
  (*(volatile u32 *)0x06064764) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062486)));
  (*(volatile u32 *)0x06064764) = (*(volatile u32 *)0x06064764) + 0x7c0;
  (*(volatile u32 *)0x06064768) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x0606476C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
  (*(volatile u32 *)0x06064770) = 0;
  (*(volatile u32 *)0x06064774) = 3;
  (*(volatile u32 *)0x06064778) = 0;
  (*(volatile u32 *)0x06064780) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062484)));
  (*(volatile u32 *)0x0606477C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
  (*(volatile u32 *)0x06064784) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
  (*(volatile u32 *)0x06064788) = 0x400;
  (*(volatile u32 *)0x0606478C) = 3;
  (*(volatile u32 *)0x06064790) = 0;
  (*(volatile u32 *)0x06064798) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062484)));
  (*(volatile u32 *)0x06064798) = (*(volatile u32 *)0x06064798) + 0x7c0;
  (*(volatile u32 *)0x06064794) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
  (*(volatile u32 *)0x0606479C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
  iVar2 = 0;
  (*(volatile u32 *)0x060647A0) = 0;
  (*(volatile u32 *)0x060647A4) = 3;
  (*(volatile u32 *)0x060647A8) = 0;
  iVar3 = 0x90;
  do {
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar2 * 2 + 0x606248e)));
    *(int *)(((u8 *)0x06064720) + iVar3) = iVar1;
    iVar1 = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248A)));
    *(int *)(iVar3 + 0x606471c) = iVar1;
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar2 * 2 + 0x606249a)));
    *(int *)(((u8 *)0x06064724) + iVar3) = iVar1;
    if (iVar2 == 5) {
      *(undefined4 *)(((u8 *)0x06064728) + iVar3) = 0x100;
    }
    else {
      *(undefined4 *)(((u8 *)0x06064728) + iVar3) = 0x400;
    }
    *(undefined4 *)(((u8 *)0x0606472C) + iVar3) = 2;
    *(undefined4 *)(((u8 *)0x06064730) + iVar3) = 0;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x18;
  } while (5 >= iVar2);
  s1st_dsp_job_new(0x33,0x606471c,0x605fd80,((s32)(5 < iVar2)));
  iVar3 = 1;
  iVar2 = 0x18;
  do {
    s1st_dsp_job_chain(0x33,iVar2 + 0x606471c,0);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x18;
  } while (iVar3 < 4);
  (*(volatile u32 *)0x06064840) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062492)));
  (*(volatile u32 *)0x0606483C) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x06062488)));
  (*(volatile u32 *)0x06064844) = s1st_tex_addr(0x60);
  (*(volatile u32 *)0x06064848) = 0x400;
  (*(volatile u32 *)0x0606484C) = 1;
  (*(volatile u32 *)0x06064850) = 1;
  s1st_dsp_job_chain(0x33,0x606483c,0);
  iVar3 = 4;
  iVar2 = 0x60;
  do {
    s1st_dsp_job_chain(0x33,iVar2 + 0x606471c,0);
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 0x18;
  } while (iVar3 < 0xc);
  f_0605F7AC();
  s1st_dsp_job_new(0x11,0x6062380,0x605fa4c,1);
  (*(volatile u32 *)0x060623D8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  s1st_dsp_job_chain(0x22,0x60623a8,0);
  (*(volatile u32 *)0x06064E58) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  (*(volatile u32 *)0x06064E54) = s1st_tex_addr(0x62);
  (*(volatile u32 *)0x06064E5C) = s1st_tex_addr(2);
  (*(volatile u32 *)0x06064E5C) = (*(volatile u32 *)0x06064E5C) + 0x1400;
  (*(volatile u32 *)0x06064E60) = 0x200;
  (*(volatile u32 *)0x06064E64) = 3;
  (*(volatile u32 *)0x06064E68) = 0;
  s1st_dsp_job_chain(0x33,0x6064e54,0);
  (*(volatile u32 *)0x06064E70) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  (*(volatile u32 *)0x06064E70) = (*(volatile u32 *)0x06064E70) + 0x400;
  (*(volatile u32 *)0x06064E6C) = s1st_tex_addr(0x61);
  (*(volatile u32 *)0x06064E74) = s1st_tex_addr(2);
  (*(volatile u32 *)0x06064E74) = (*(volatile u32 *)0x06064E74) + 0x1800;
  (*(volatile u32 *)0x06064E78) = 0x400;
  (*(volatile u32 *)0x06064E7C) = 2;
  (*(volatile u32 *)0x06064E80) = 0;
  s1st_dsp_job_chain(0x33,0x6064e6c,0);
  (*(volatile u32 *)0x06062414) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  s1st_dsp_job_chain(0x22,0x60623e4,0);
  (*(volatile u32 *)0x06064E88) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  (*(volatile u32 *)0x06064E84) = s1st_tex_addr(100);
  (*(volatile u32 *)0x06064E8C) = s1st_tex_addr(3);
  (*(volatile u32 *)0x06064E8C) = (*(volatile u32 *)0x06064E8C) + 0xa00;
  (*(volatile u32 *)0x06064E90) = 0x100;
  (*(volatile u32 *)0x06064E94) = 3;
  (*(volatile u32 *)0x06064E98) = 0;
  s1st_dsp_job_chain(0x33,0x6064e84,0);
  (*(volatile u32 *)0x06064EA0) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  (*(volatile u32 *)0x06064EA0) = (*(volatile u32 *)0x06064EA0) + 0x200;
  (*(volatile u32 *)0x06064E9C) = s1st_tex_addr(99);
  (*(volatile u32 *)0x06064EA4) = s1st_tex_addr(3);
  (*(volatile u32 *)0x06064EA4) = (*(volatile u32 *)0x06064EA4) + 0xc00;
  (*(volatile u32 *)0x06064EA8) = 0x200;
  (*(volatile u32 *)0x06064EAC) = 2;
  (*(volatile u32 *)0x06064EB0) = 0;
  s1st_dsp_job_chain(0x33,0x6064e9c,0);
  (*(volatile u32 *)0x06064EB4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060624A2)));
  (*(volatile u32 *)0x06064EB4) = (*(volatile u32 *)0x06064EB4) + 0x200;
  (*(volatile u32 *)0x06064EB8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  (*(volatile u32 *)0x06064EBC) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x060624A4)));
  (*(volatile u32 *)0x06064EBC) = (*(volatile u32 *)0x06064EBC) + 0x200;
  (*(volatile u32 *)0x06064EC0) = 0x300;
  (*(volatile u32 *)0x06064EC4) = 2;
  (*(volatile u32 *)0x06064EC8) = 0;
  s1st_dsp_job_chain(0x33,0x6064eb4,0);
  s1st_dsp_job_new(0x11,0x6062420,0x605fc1c,1);
  (*(volatile u32 *)0x06062478) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  s1st_dsp_job_chain(0x22,0x6062448,0);
  (*(volatile u32 *)0x0606574C) = s1st_tex_addr(0x60);
  (*(volatile u32 *)0x06065750) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0606248C)));
  (*(volatile u32 *)0x06065754) = s1st_tex_addr(0x6c);
  (*(volatile u32 *)0x06065758) = 0x400;
  (*(volatile u32 *)0x0606575C) = 1;
  (*(volatile u32 *)0x06065760) = 0;
  s1st_dsp_job_chain(0x33,0x606574c,0);
  return;
}

