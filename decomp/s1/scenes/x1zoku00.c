/* X1ZOKU00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define f_0605F1DC ((s32 (*)())FN(0x0605F1DC))
void f_0605F670(void);

ORIG(0x0605F670) void f_0605F670(void)
{
  int iVar1;
  int iVar2;
  dword a1;
  int iVar3;
  
  (*(volatile u16 *)0x0605FB10) = 0x1c;
  iVar2 = 0;
  a1 = 0x605f994;
  iVar3 = 0;
  do {
    s1st_dsp_job_new(0x11,iVar3 + 0x605f91c,FN(0x0605F2DC),1);
    iVar1 = s1st_tex_addr((u16)((int)*(undefined2 *)(iVar2 * 2 + 0x605fb10)));
    *(int *)(a1 + 0x30) = iVar1;
    s1st_dsp_job_new(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x28;
  } while (iVar2 < 1);
  (*(volatile u32 *)0x06060590) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB10)));
  (*(volatile u32 *)0x06060594) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB12)));
  (*(volatile u32 *)0x06060598) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB12)));
  (*(volatile u32 *)0x060605A0) = 0;
  (*(volatile u32 *)0x060605A4) = 0;
  (*(volatile u32 *)0x0606059C) = 0x400;
  (*(volatile u32 *)0x060605A8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB10)));
  (*(volatile u32 *)0x060605A8) = (*(volatile u32 *)0x060605A8) + 0x7c0;
  (*(volatile u32 *)0x060605AC) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB12)));
  (*(volatile u32 *)0x060605B0) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB12)));
  (*(volatile u32 *)0x060605B4) = 0;
  (*(volatile u32 *)0x060605B8) = 0;
  (*(volatile u32 *)0x060605BC) = 0;
  s1st_dsp_job_new(0x33,0x6060590,FN(0x0605F5B0),1);
  iVar2 = 0;
  iVar3 = 0;
  do {
    s1st_dsp_job_chain(0x33,iVar3 + 0x6060590,0);
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x18;
  } while (iVar2 < 2);
  f_0605F1DC();
  s1st_dsp_job_new(0x11,0x605fa48,FN(0x0605F42C),1);
  (*(volatile u32 *)0x0605FAC8) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB14)));
  s1st_dsp_job_chain(0x22,0x605fa98,0);
  (*(volatile u32 *)0x060615F4) = s1st_tex_addr((u16)((int)(*(volatile u16 *)0x0605FB14)));
  (*(volatile u32 *)0x060615F0) = s1st_tex_addr(0);
  (*(volatile u32 *)0x060615F8) = s1st_tex_addr(0x13);
  (*(volatile u32 *)0x060615FC) = 0x200;
  (*(volatile u32 *)0x06061600) = 3;
  (*(volatile u32 *)0x06061604) = 1;
  s1st_dsp_job_chain(0x33,0x60615f0,0);
  return;
}

