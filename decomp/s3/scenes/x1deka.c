/* X1DEKA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_06060B14 ((s32 (*)())FN(0x06060B14))
void f_06060ED4(void);

ORIG(0x06060ED4) void f_06060ED4(void)
{
  int iVar1;
  int a1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060622C4) = s1st_vdp1_slot_alloc(iVar1,0x40,0x40,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062300) = s1st_vdp1_slot_alloc(iVar1,0x20,0x40,1,0,0x10);
  s1st_dsp_job_new(0x11,0x606226c,FN(0x06060DA4),1);
  s1st_dsp_job_chain(0x22,0x6062294,0);
  s1st_dsp_job_chain(0x22,0x60622d0,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062364) = s1st_vdp1_slot_alloc(iVar1,0x30,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060623A0) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x606230c,FN(0x06060DA4),1);
  s1st_dsp_job_chain(0x22,0x6062334,0);
  s1st_dsp_job_chain(0x22,0x6062370,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062404) = s1st_vdp1_slot_alloc(iVar1,0x30,0xc,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06062440) = s1st_vdp1_slot_alloc(iVar1,0x18,0xc,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60623ac,FN(0x06060C20),1);
  s1st_dsp_job_chain(0x22,0x60623d4,0);
  s1st_dsp_job_chain(0x22,0x6062410,0);
  f_06060B14();
  (*(volatile u32 *)0x06064A18) = (*(volatile u32 *)0x060622C4);
  (*(volatile u32 *)0x06064A14) = s1st_tex_addr(0x47);
  (*(volatile u32 *)0x06064A1C) = s1st_tex_addr(0x15);
  (*(volatile u32 *)0x06064A20) = 0x1000;
  (*(volatile u32 *)0x06064A24) = 3;
  (*(volatile u32 *)0x06064A28) = 1;
  (*(volatile u32 *)0x06064A30) = (*(volatile u32 *)0x06062300);
  (*(volatile u32 *)0x06064A2C) = s1st_tex_addr(0x4a);
  (*(volatile u32 *)0x06064A34) = s1st_tex_addr(0x4b);
  (*(volatile u32 *)0x06064A38) = 0x800;
  (*(volatile u32 *)0x06064A3C) = 3;
  (*(volatile u32 *)0x06064A40) = 1;
  (*(volatile u32 *)0x06064A48) = (*(volatile u32 *)0x06062364);
  (*(volatile u32 *)0x06064A44) = s1st_tex_addr(0x4c);
  (*(volatile u32 *)0x06064A4C) = s1st_tex_addr(0x43);
  (*(volatile u32 *)0x06064A4C) = (*(volatile u32 *)0x06064A4C) + 0x900;
  (*(volatile u32 *)0x06064A50) = 0x480;
  (*(volatile u32 *)0x06064A54) = 3;
  (*(volatile u32 *)0x06064A58) = 1;
  (*(volatile u32 *)0x06064A60) = (*(volatile u32 *)0x06062364);
  (*(volatile u32 *)0x06064A5C) = s1st_tex_addr(0x4c);
  (*(volatile u32 *)0x06064A64) = s1st_tex_addr(0x48);
  (*(volatile u32 *)0x06064A64) = (*(volatile u32 *)0x06064A64) + 0x900;
  (*(volatile u32 *)0x06064A68) = 0x480;
  (*(volatile u32 *)0x06064A6C) = 3;
  (*(volatile u32 *)0x06064A70) = 1;
  (*(volatile u32 *)0x06064A78) = (*(volatile u32 *)0x060623A0);
  (*(volatile u32 *)0x06064A74) = s1st_tex_addr(0x4d);
  (*(volatile u32 *)0x06064A7C) = s1st_tex_addr(0x44);
  (*(volatile u32 *)0x06064A7C) = (*(volatile u32 *)0x06064A7C) + 0x480;
  (*(volatile u32 *)0x06064A80) = 0x240;
  (*(volatile u32 *)0x06064A84) = 3;
  (*(volatile u32 *)0x06064A88) = 1;
  (*(volatile u32 *)0x06064A90) = (*(volatile u32 *)0x060623A0);
  (*(volatile u32 *)0x06064A8C) = s1st_tex_addr(0x4d);
  (*(volatile u32 *)0x06064A94) = s1st_tex_addr(0x49);
  (*(volatile u32 *)0x06064A94) = (*(volatile u32 *)0x06064A94) + 0x480;
  (*(volatile u32 *)0x06064A98) = 0x240;
  (*(volatile u32 *)0x06064A9C) = 3;
  (*(volatile u32 *)0x06064AA0) = 1;
  (*(volatile u32 *)0x06064AA8) = (*(volatile u32 *)0x06062404);
  (*(volatile u32 *)0x06064AA4) = s1st_tex_addr(0x50);
  (*(volatile u32 *)0x06064AA4) = (*(volatile u32 *)0x06064AA4) + 0x480;
  (*(volatile u32 *)0x06064AAC) = s1st_tex_addr(0x43);
  (*(volatile u32 *)0x06064AAC) = (*(volatile u32 *)0x06064AAC) + 0x480;
  (*(volatile u32 *)0x06064AB0) = 0x240;
  (*(volatile u32 *)0x06064AB4) = 3;
  (*(volatile u32 *)0x06064AB8) = 0;
  (*(volatile u32 *)0x06064AC0) = (*(volatile u32 *)0x06062404);
  (*(volatile u32 *)0x06064ABC) = s1st_tex_addr(0x52);
  (*(volatile u32 *)0x06064ABC) = (*(volatile u32 *)0x06064ABC) + 0x480;
  (*(volatile u32 *)0x06064AC4) = s1st_tex_addr(0x48);
  (*(volatile u32 *)0x06064AC4) = (*(volatile u32 *)0x06064AC4) + 0x480;
  (*(volatile u32 *)0x06064AC8) = 0x240;
  (*(volatile u32 *)0x06064ACC) = 3;
  (*(volatile u32 *)0x06064AD0) = 0;
  (*(volatile u32 *)0x06064AD8) = (*(volatile u32 *)0x06062440);
  (*(volatile u32 *)0x06064AD4) = s1st_tex_addr(0x51);
  (*(volatile u32 *)0x06064AD4) = (*(volatile u32 *)0x06064AD4) + 0x240;
  (*(volatile u32 *)0x06064ADC) = s1st_tex_addr(0x44);
  (*(volatile u32 *)0x06064ADC) = (*(volatile u32 *)0x06064ADC) + 0x240;
  (*(volatile u32 *)0x06064AE0) = 0x120;
  (*(volatile u32 *)0x06064AE4) = 3;
  (*(volatile u32 *)0x06064AE8) = 0;
  (*(volatile u32 *)0x06064AF0) = (*(volatile u32 *)0x06062440);
  (*(volatile u32 *)0x06064AEC) = s1st_tex_addr(0x53);
  (*(volatile u32 *)0x06064AEC) = (*(volatile u32 *)0x06064AEC) + 0x240;
  (*(volatile u32 *)0x06064AF4) = s1st_tex_addr(0x49);
  (*(volatile u32 *)0x06064AF4) = (*(volatile u32 *)0x06064AF4) + 0x240;
  (*(volatile u32 *)0x06064AF8) = 0x120;
  (*(volatile u32 *)0x06064AFC) = 3;
  (*(volatile u32 *)0x06064B00) = 0;
  uVar2 = 0;
  iVar1 = 0;
  do {
    a1 = iVar1 + 0x6064a14;
    iVar1 = iVar1 + 0x18;
    s1st_dsp_job_chain(0x33,a1,0);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 10);
  return;
}

