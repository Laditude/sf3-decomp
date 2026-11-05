/* X1BTLP10.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605F87C ((s32 (*)())0x0605F87C)
#define f_06060F30 ((s32 (*)())0x06060F30)
#define f_06061040 ((s32 (*)())0x06061040)
undefined4 f_0605E8B0(void);
undefined4 f_06060C88(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5);

ORIG(0x0605E8B0) undefined4 f_0605E8B0(void)
{
  int iVar1;
  
  s1st_DEC0(0x100000);
  iVar1 = f_0605F87C(0x2000);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x006_light_tint(-4,-5,-4);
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

ORIG(0x06060C88) undefined4 f_06060C88(short param_1,undefined4 param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  u32 pipe_frame[85];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  short sVar4;
  int iVar2;
  int iVar3;
  code *pcVar5;
  undefined2 uVar6;
  dword dVar7;
  int iVar8;
  int iVar9;
  int a0;
  
  a0 = (int)param_1;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  (*(int *)((u8 *)pipe_frame + 0x128)) = param_3;
  sVar4 = f_06060F30(a0,((short *)((u8 *)pipe_frame + 0x0)),0);
  iVar9 = (int)sVar4;
  sVar4 = f_06061040(a0,((undefined2 *)((u8 *)pipe_frame + 0x94)),0);
  iVar8 = (int)sVar4;
  if ((iVar9 == 0) && (iVar8 == 0)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    iVar8 = x002_flag_test(0x11e);
    if (iVar8 == 0) {
      return 1;
    }
    iVar8 = s1st_text_cell_addr(10,10);
    dVar7 = 0x6060c84;
    pcVar5 = (code *)0x600d298;
    goto LAB_06060d06;
  }
  if (iVar8 == 0) {
LAB_06060d24:
    bVar1 = true;
  }
  else {
    iVar2 = s1st_rand_n(4);
    bVar1 = false;
    if (iVar2 != 0) goto LAB_06060d24;
  }
  if (!bVar1) {
    iVar8 = s1st_rand_n(iVar8);
    uVar6 = ((undefined2 *)((u8 *)pipe_frame + 0x94))[iVar8];
    *param_4 = 0;
    param_4[3] = 1;
    param_4[4] = uVar6;
    param_4[5] = 0xffff;
    return 1;
  }
  s1st_rand_n(2);
  iVar8 = s1st_rand_n(iVar9);
  iVar2 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar8];
  *param_4 = 1;
  iVar8 = s1st_rand_n(5);
  sVar4 = (short)iVar8;
  if ((sVar4 == 0) || (sVar4 == 4)) {
    iVar8 = x002_get_unit_record(a0);
    iVar9 = x002_spell_data(3);
    if (*(byte *)(iVar8 + 0x84) < *(byte *)(iVar9 + 0x12)) goto LAB_06060e72;
    param_4[1] = 3;
    uVar6 = 4;
LAB_06060e7e:
    param_4[2] = uVar6;
  }
  else {
    if (sVar4 != 2) {
LAB_06060e72:
      param_4[1] = 0x25;
      uVar6 = 2;
      goto LAB_06060e7e;
    }
    param_4[1] = 0xd;
    param_4[2] = 3;
    iVar8 = 0;
    iVar2 = -1;
    if (0 < iVar9) {
      do {
        iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar8]);
        if (*(char *)(iVar3 + 0x9f) == '\0') {
          iVar2 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar8];
          break;
        }
        iVar8 = (int)(short)((short)iVar8 + 1);
      } while (iVar8 < iVar9);
    }
    iVar8 = x002_get_unit_record(a0);
    iVar3 = x002_spell_data(0xd);
    if (*(byte *)(iVar8 + 0x84) < *(byte *)(iVar3 + 0xe)) {
      iVar2 = -1;
    }
    if (iVar2 == -1) {
      iVar8 = s1st_rand_n(iVar9);
      iVar2 = (int)((short *)((u8 *)pipe_frame + 0x0))[iVar8];
      iVar8 = s1st_rand_n(2);
      if (iVar8 != 0) {
        iVar8 = x002_get_unit_record(a0);
        iVar9 = x002_spell_data(3);
        if (*(byte *)(iVar9 + 0x12) <= *(byte *)(iVar8 + 0x84)) {
          param_4[1] = 3;
          uVar6 = 4;
          goto LAB_06060e7e;
        }
      }
      goto LAB_06060e72;
    }
  }
  iVar8 = x012_list_spell_targets
                    (iVar2,(int)(short)param_4[1],(int)(short)param_4[2],(int)(param_4 + 4),(*(int *)((u8 *)pipe_frame + 0x128))
                    );
  param_4[3] = (short)iVar8;
  iVar8 = x002_flag_test(0x11e);
  if (iVar8 == 0) {
    return 1;
  }
  iVar8 = s1st_text_cell_addr(10,10);
  pcVar5 = (code *)0x600d2b4;
  dVar7 = (dword)(short)param_4[3];
LAB_06060d06:
  (*pcVar5)(dVar7,iVar8);
  s1st_wait_frames(10);
  return 1;
}

