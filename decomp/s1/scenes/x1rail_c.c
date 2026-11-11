/* X1RAIL_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF54 ((s32 (*)())FN(0x0605EF54))
int f_0605E084(void);
void f_0605E1C8(int param_1,int param_2);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  f_0605EF54(0x3d,0xa0a);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1C8) void f_0605E1C8(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060604C8) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060604C8));
    (*(volatile u32 *)0x060604C8) = 0;
  }
  (*(volatile u32 *)0x060604C8) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x97c,(*(volatile u32 *)0x060604C8),0,-1);
  x003_print_msg(0x97d,(*(volatile u32 *)0x060604C8),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060604C8),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E19C ((s32 (*)())FN(0x0605E19C))
#define f_0605E274 ((s32 (*)())FN(0x0605E274))
void f_0605E6A4(int param_1);

ORIG(0x0605E6A4) void f_0605E6A4(int param_1)
{
  /* funcdiff: --stub 0028C000=-1,0028C00C=0,0028C018=-1,0028C024=0,0028C048=0,0601276C=0,060368A8=0,060369D4=0,06036914=0 --nargs 0028C00C=1,0028C018=3,0028C024=1,0028C048=2,060368A8=4,06036914=2 */
  /* the church menu overlay is not loaded in this state; its entries answer cancel so both versions run past them; the jingle wait and the message windows answer at once */
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  short sVar2;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  uint a0;
  int iVar9;
  uint a1;
  undefined4 uVar10;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  pipe_frame[32] = 0;       /* bVar3: no member without a unit record */
  pipe_frame[33] = x002_flag_test(0x22e);   /* iVar4 */
  x002_flag_set(0x22e);
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x979,0x979);
  iVar5 = (*(code *)0x2431270)(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        pipe_frame[32] = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605E274(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    a1 = (uint)*(short *)(iVar9 + iVar5 * 2 + 0x2c);
    a0 = a1 & 0xff;
    puVar7 = (ushort *)x002_item_data((u8)(a0));
    uVar1 = *puVar7;
    pipe_frame[31] = uVar1 >> 2;
    iVar9 = x002_item_data((u8)(a0));
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!pipe_frame[32]) {
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06060DE4) + 4,(int)(*(volatile s16 *)0x060604C4),0x14,0x81);
        x003_msg_arg_set((u8)(a0),2);
        x003_msg_window((*(volatile u32 *)0x06060DE4) + 5,(int)(*(volatile s16 *)0x060604C4),0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,(u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)),a1 & 0xff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06060DE4) + 6,(int)(*(volatile s16 *)0x060604C4),0x14,0x81);
            x003_windows_close_all();
            uVar10 = 0xffffffff;
            goto LAB_x;
          }
          sVar2 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar2);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          (*(code *)0x2718098)();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar2,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605E19C(-pipe_frame[31]);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  uVar10 = 0;
  s1st_sound_cmd(0x101);
  f_0605E1C8(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06060DE4) + 3,0x5a,0x14,0x81);
LAB_x:
  if (pipe_frame[33] == 0) {
    x002_flag_clear(0x22e);
  }
  return;
}

