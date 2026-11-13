/* X1OBAJIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* option FIX_STORICH_CHICKEN (options.h), its Benetram clause: the visit's cutscene cast (flag 0x390, battle 16 won),
 * 0x0605FEBC, places actor 61 (the advisor's seat, Benetram's own spot, angle and script, as the header does) with sprite
 * 0x7F, the vagabond; his own is 0x4C. Only the cast's first code word (s16) is written, here, data and no function's
 * text */
#if OPT_FIX_STORICH_CHICKEN
DATA_AT(0x0605FEBC) const u8 x1obajin_benetram[2] = { 0x00, 0x4C };
#endif
#define f_0605E8C0 ((s32 (*)())FN(0x0605E8C0))
#define f_0605EE64 ((s32 (*)())FN(0x0605EE64))
void f_0605E080(void);
void f_0605E168(void);
int f_0605E208(void);
int f_0605E260(void);
int f_0605E2C0(void);
void f_0605E314(void);
undefined4 f_0605E364(void);
int f_0605EA08(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_portrait_preload(1);
  iVar1 = x002_flag_test(0x44e);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_say(1,0x80);
    x022_wait(5);
    x022_actor_set_anim(1,1);
    x022_actor_turn_to(1,0x3f00);
    x022_wait(0x14);
    x022_actor_turn_to(1,-0x3f00);
    x022_wait(0x28);
    x022_actor_turn_toward(1,0);
    x022_wait(10);
    x022_say(1,0x80);
    x002_flag_set(0x44e);
  }
  else {
    x022_actor_turn_toward(1,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x974;
    x022_say(1,0x80);
    x022_actor_turn_to(1,0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  x002_cutscene_begin();
  x022_portrait_preload(6);
  x022_actor_turn_toward(6,0);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_say(6,0x80);
  x022_wait(10);
  x022_actor_run_script(6,0x6060b08);
  x022_actor_wait_script(6);
  x022_actor_set_anim(6,3);
  x022_actor_wait_anim(6);
  x022_say(6,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E208) int f_0605E208(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = f_0605EA08(0x3d,0x99b);
  if (iVar1 == 0) {
    x022_actor_turn_toward(0x3d,0);
    (*(volatile u32 *)0x06023B04) = 0x971;
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E260) int f_0605E260(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0);
  iVar1 = f_0605EA08(0x3d,0x99b);
  if ((iVar1 == 0) && ((*(volatile u32 *)0x06060414) != 0)) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06060414);
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2C0) int f_0605E2C0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3e,0);
  (*(volatile u32 *)0x06023B04) = 0x993;
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E314) void f_0605E314(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x0606067C) = (*(volatile u32 *)0x0606067C) + -1;
  if ((*(volatile u32 *)0x0606067C) == 0x28) {
    s1st_sound_cmd(0x242);
  }
  if ((*(volatile u32 *)0x0606067C) == 0) {
    s1st_sound_cmd(0x242);
    iVar1 = s1st_rand_n(300);
    (*(volatile u32 *)0x0606067C) = iVar1 + 300;
  }
  return;
}

ORIG(0x0605E364) undefined4 f_0605E364(void)
{
  undefined2 *puVar1;
  int iVar2;
  uint uVar3;
  dword dVar4;
  
  iVar2 = x002_flag_test(0x44d);
  if (iVar2 == 0) {
    s1st_task_add(FN(0x0605E314),0x100);
    x002_cutscene_begin();
    f_0605EE64(3,0);
    bank_s1_file_load_wait(0x481,0x210000);
    x005_sprite_register_sheet(0x210000);
    x022_cutscene_start(0x60602dc);
    x022_portrait_preload(2);
    x022_portrait_preload(3);
    x022_portrait_preload(1);
    x022_actor_set_pos(0,0x4b00000,0x3100000);
    x022_camera_move(0x4c00000,-1,0x2c00000,0);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    uVar3 = x002_force_nibble_get(0x10);
    if ((uVar3 & 7) == 0) {
      x022_actor_set_pos(4,0x10000000,0x10000000);
    }
    uVar3 = x002_force_nibble_get(0x18);
    if ((uVar3 & 7) == 0) {
      x022_actor_set_pos(6,0x10000000,0x10000000);
    }
    iVar2 = x002_flag_test(0x45e);
    if (iVar2 == 0) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    x022_set_color_base(-0x20,-0x20,-0x20);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    x022_actor_boing(2,1);
    x022_wait(0x14);
    x022_actor_turn_toward(2,3);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_turn_toward(3,2);
    x022_wait(0x14);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(0xf);
    x022_say(3,0x80);
    x022_wait(5);
    x022_actor_boing(1,1);
    x022_wait(0x14);
    x022_actor_turn_toward(1,3);
    x022_wait(5);
    x022_say(1,0x80);
    x022_portrait_preload(0);
    x022_wait(0x28);
    x022_actor_turn_to(0,0x4100);
    x022_wait(0x14);
    x022_actor_turn_to(0,-0x4100);
    x022_wait(0x28);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(0x14);
    x022_say(0,0x80);
    x022_portrait_preload(2);
    x022_actor_turn_to(2,-0x2000);
    x022_wait(0x1e);
    x022_actor_turn_to(2,-0x6000);
    x022_wait(0x14);
    x022_actor_turn_to(2,0x2000);
    x022_wait(0xf);
    x022_say(2,0x80);
    x022_portrait_preload(3);
    x022_wait(5);
    x022_actor_boing(3,1);
    x022_wait(0x14);
    x022_actor_turn_to(3,0);
    x022_wait(0x14);
    x022_say(3,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(0x14);
    x022_say(1,0x80);
    x022_portrait_preload(2);
    x022_wait(5);
    x022_actor_turn_toward(2,1);
    x022_wait(0xf);
    x022_say(2,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_turn_toward(0,0x3d);
    x022_wait(0xf);
    x022_say(0,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(0xf);
    x022_actors_face_each_other(0,3);
    x022_wait(0x14);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(3,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(0x14);
    x022_actor_run_script(3,0x6060680);
    x022_actor_wait_script(3);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x022_actor_set_anim(1,0);
    x002_flag_set(0x44d);
    x002_force_nibble_set(0x1c,0);
    x002_force_party_resize(0xc);
  }
  else {
    x002_cutscene_begin();
    iVar2 = x002_flag_test(0x390);
    if (iVar2 != 0) {
      x022_cutscene_start(0x605febc);
    }
    iVar2 = x002_flag_test(0x45e);
    if (iVar2 == 0) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    iVar2 = x002_flag_test(0x38c);
    if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x429), iVar2 == 0)) {
      dVar4 = 0x605ff04;
    }
    else {
      dVar4 = 0x60600e4;
    }
    f_0605E8C0(dVar4);
    (*(volatile u32 *)0x06023AA4) = dVar4;
    uVar3 = x002_force_nibble_get(0x38);
    if ((uVar3 & 7) != 0) {
      x022_actor_set_anim(0xe,2);
      x022_actor_run_script(0xe,0x605fddc);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
      iVar2 = x002_flag_test(0x38c);
      if (iVar2 == 0) {
        iVar2 = x002_flag_test(0x429);
        if (iVar2 == 0) {
          uVar3 = x002_force_nibble_get(0x18);
          if ((uVar3 & 7) != 0) {
            x022_actors_add(0x60603e4);
          }
          x022_actor_set_pos(3,0x10000000,0x10000000);
          x022_actor_set_pos(7,0x10000000,0x10000000);
          x022_set_talk(0x6060418);
          (*(volatile u32 *)0x06060414) = 0x971;
        }
        else {
          x022_set_talk(0x606049c);
          (*(volatile u32 *)0x06060414) = 0x97c;
        }
      }
      else {
        x022_set_talk(0x6060544);
        (*(volatile u32 *)0x06060414) = 0x987;
      }
    }
    iVar2 = x002_flag_test(0x38c);
    if (iVar2 == 0) {
      x022_set_color_base(-0x20,-0x20,-0x20);
    }
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EA08) int f_0605EA08(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s1_file_load_wait(0x15f,0x6078000);
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  iVar1 = 10;
  s1st_debug_print(0x605ea00,10,0xf);
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x994);
      break;
    case 2:
      bank_s1_zero(param_2 + 6,0x994);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s1_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605EDE0) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060F28, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605EE08) void sc_card_end_draw(void)
{
    s1st_05544(0x06060F48, MEM32(0x06023A18) + 0xA0000);
}
