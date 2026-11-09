/* X1BLANCH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF60 ((s32 (*)())FN(0x0605EF60))
int f_0605E074(void);
void f_0605E1D8(int param_1,int param_2);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605EF60(0x3d,0xa11);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1D8) void f_0605E1D8(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060690) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060690));
    (*(volatile u32 *)0x06060690) = 0;
  }
  (*(volatile u32 *)0x06060690) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x983,(*(volatile u32 *)0x06060690),0,-1);
  x003_print_msg(0x984,(*(volatile u32 *)0x06060690),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060690),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E1AC ((s32 (*)())FN(0x0605E1AC))
#define f_0605E284 ((s32 (*)())FN(0x0605E284))
int f_0605E0A0(void);
int f_0605E6AC(int param_1);

ORIG(0x0605E0A0) int f_0605E0A0(void)
{
  /* funcdiff: --stub 06070210=0,060701F8=0,0605EF60=0,0602A330=0,0602A33C=0 --nargs 06070210=2,060701F8=2,0605EF60=2,0602A330=0,0602A33C=0 */
  /* cutscene: the engine calls and the in-file wait child are stubbed so the grid runs the whole sequence; each call's arguments are compared */
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  f_0605EF60(0x3d,0xa11);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E6AC) int f_0605E6AC(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2 */
  /* church menu (not loaded in the test state, answering -1) and message windows (waits) stubbed; the arguments of each call are compared */
  s16 list[62];
  int value;
  int found;
  int ret;
  int n;
  int slot;
  int i;
  int item;
  int id;
  s16 *p;
  int sel;
  int member;

  found = 0;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x980,0x980);
  n = (*(code *)0x2431230)(0,list);
  i = 0;
  if (0 < n) {
    p = list;
    do {
      id = x002_get_unit_record((int)*p);
      i = i + 1;
      if (*(short *)(id + 0x36) == 0) {
        found = 1;
        break;
      }
      p = p + 1;
    } while (i < n);
  }
  f_0605E284(1);
  slot = 0;
  do {
    id = x002_get_unit_record(param_1);
    item = (int)*(short *)(id + slot * 2 + 0x2c);
    id = item & 0x1ff;
    value = (*(u16 *)x002_item_data(id)) >> 2;
    if ((*(byte *)(x002_item_data(id) + 3) & 1) != 0) {
      ret = x002_give_item(param_1,item);
      if (ret == -1) {
        if (found == 0) {
          x003_msg_window((*(volatile u32 *)0x06061380) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(id,2);
          x003_msg_window((*(volatile u32 *)0x06061380) + 7,0x57,0x14,0x81);
          *(undefined2 *)(x002_get_unit_record(param_1) + slot * 2 + 0x2c) = 0;
          x002_depot_add(item);
          f_0605E1AC(-value);
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06061380) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(id,2);
        x003_msg_window((*(volatile u32 *)0x06061380) + 5,0x57,0x14,0x81);
        while( true ) {
          sel = (*(code *)0x28c018)(1,0,item & 0x1ff);
          x003_windows_close_all();
          if (sel == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06061380) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return ret;
          }
          member = (int)list[sel];
          if (*(short *)(x002_get_unit_record(member) + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item(member,item);
      }
      *(undefined2 *)(x002_get_unit_record(param_1) + slot * 2 + 0x2c) = 0;
      f_0605E1AC(-value);
    }
    slot = slot + 1;
  } while (slot < 2);
  *(undefined1 *)(x002_get_unit_record(param_1) + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E1D8(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06061380) + 3,0x57,0x14,0x81);
  return 0;
}

