/* X1BTLP09.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605F85C ((s32 (*)())FN(0x0605F85C))
#define f_06060DCC ((s32 (*)())FN(0x06060DCC))
#define f_06060EDC ((s32 (*)())FN(0x06060EDC))
undefined4 f_0605E890(void);
undefined4 f_06060C64(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);

ORIG(0x0605E890) undefined4 f_0605E890(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  iVar1 = f_0605F85C(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x006_light_tint(-3,-8,-1);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  iVar1 = x007_unit_obj(0x80);
  if (iVar1 != 0) {
    iVar1 = x007_unit_obj(0x80);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x007_unit_obj(0x80);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  return 0;
}

ORIG(0x06060C64) undefined4 f_06060C64(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,060700D8=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,060700D8=4,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  u32 pipe_frame[82];   /* the stack locals at Ghidra's offsets */
  undefined2 uVar1;
  bool bVar2;
  short sVar4;
  short sVar5;
  int iVar3;
  int iVar6;
  
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  sVar4 = f_06060DCC((int)param_1,((short *)((u8 *)pipe_frame + 0x0)),0);
  sVar5 = f_06060EDC((int)param_1,((undefined2 *)((u8 *)pipe_frame + 0x94)),0);
  iVar6 = (int)sVar5;
  if ((sVar4 == 0) && (iVar6 == 0)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    return 1;
  }
  if (iVar6 != 0) {
    iVar3 = s1st_rand_n(3);
    bVar2 = false;
    if (iVar3 == 0) goto LAB_06060cd6;
  }
  bVar2 = true;
LAB_06060cd6:
  if (bVar2) {
    s1st_rand_n(2);
    iVar6 = s1st_rand_n((int)sVar4);
    sVar4 = ((short *)((u8 *)pipe_frame + 0x0))[iVar6];
    *param_4 = 1;
    iVar6 = s1st_rand_n(2);
    if ((short)iVar6 == 0) {
      param_4[1] = 0x4c;
      param_4[2] = 1;
    }
    else {
      param_4[1] = 0x25;
      param_4[2] = 2;
    }
    iVar6 = x012_list_spell_targets
                      ((int)sVar4,(int)(short)param_4[1],(int)(short)param_4[2],(int)(param_4 + 4),
                       param_3);
    param_4[3] = (short)iVar6;
    iVar6 = x002_flag_test(0x11e);
    if (iVar6 != 0) {
      iVar6 = s1st_text_cell_addr(10,10);
      s1st_print_hex((int)(short)param_4[3],iVar6);
      s1st_wait_frames(10);
    }
  }
  else {
    iVar6 = s1st_rand_n(iVar6);
    uVar1 = ((undefined2 *)((u8 *)pipe_frame + 0x94))[iVar6];
    *param_4 = 0;
    param_4[3] = 1;
    param_4[4] = uVar1;
    param_4[5] = 0xffff;
  }
  return 1;
}

