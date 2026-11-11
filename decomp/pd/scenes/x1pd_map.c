/* X1PD_MAP.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_060616EC ((s32 (*)())FN(0x060616EC))
undefined4 f_0605E06C(void);
void f_060618B0(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  x006_light_tint(-4,-4,-5);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  return 0;
}

ORIG(0x060618B0) void f_060618B0(void)
{
  int a0;
  
  a0 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060629E4) = s1st_vdp1_slot_alloc(a0,0x30,0x30,1,0,0x10);
  s1st_dsp_job_new(0x11,0x606298c,FN(0x0606178C),1);
  s1st_dsp_job_chain(0x22,0x60629b4,0);
  f_060616EC();
  (*(volatile u32 *)0x06063DD8) = (*(volatile u32 *)0x060629E4);
  (*(volatile u32 *)0x06063DD4) = s1st_tex_addr(0x4f);
  (*(volatile u32 *)0x06063DDC) = s1st_tex_addr(0x4e);
  (*(volatile u32 *)0x06063DE8) = 1;
  (*(volatile u32 *)0x06063DE4) = 2;
  (*(volatile u32 *)0x06063DE0) = 0xa0f;
  s1st_dsp_job_chain(0x33,0x6063dd4,0);
  return;
}

