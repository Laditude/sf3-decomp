/* lib_xdisc.c: S3 scene functions that the other discs' scene files share (S1's, S2's and the Premium Disc's ports,
 * tools/decomp/scenes.py --disc), moved here from one scene's own C by tools/decomp/scene_promote.py, which
 * appends them. Each block is written from that file's ORIG (its macros applied); every address of the file goes
 * through a LIBSYM (scs_<file>_<address>, or the one a lib file already gives the literal), the file's functions,
 * library functions and variables the C names through the literal they line up with, cast to their type. The
 * x1<name>.c ORIG stays until scene_promote.py unown takes it out (the file's own C takes the place of a library
 * copy). Ghidra's types carry lib_scnpipe.c's gh_ prefix (the same typedefs again below). */
#include "scene.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
typedef unsigned char gh_undefined, gh_undefined1, gh_byte;
typedef unsigned short gh_undefined2, gh_word, gh_ushort;
typedef unsigned int gh_undefined4, gh_dword, gh_uint;
typedef unsigned long long gh_undefined8, gh_ulonglong;
typedef long long gh_longlong;
typedef int gh_bool;
typedef s32 gh_code();
#ifndef GH_CONCAT44
#define GH_CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))
#endif

/* ---- tools/decomp/scene_promote.py ---- */
extern s32 brk3_any_flag_423(void);
extern s32 cas_read_9bc(void);
extern s32 cas_read_9c1(void);
extern s32 cas_read_9c2(void);
extern s32 cas_read_9c3(void);
extern s32 cas_read_9c4(void);
extern s32 cas_read_9c6(void);
extern s32 cas_read_9c7(void);
extern s32 cas_read_9c8(void);
extern s32 cas_read_9c9(void);
extern s32 bin_read_9b6(void);
extern s32 bin_read_9b7(void);
extern void bin_doors_back(void);
extern s32 btl303_gate_flags(s32 get, s32 v);
extern void b305_light_back(void);
extern void btl310_unit_mark(s32 unit, s32 on, s32 slot);
extern void s316_line_9bd(void);
extern s32 s317_slots(s16 group);
extern s32 s318_sound(void);
extern s32 face_step(u8 *o);
extern void range_mark(u8 *range, s32 x, s32 y);
extern s32 sc_btl330_0606210C(void);
extern void sc_bubble_0605E494(void);
extern void sc_bubble_0605E51C(void);
extern int sc_dlmant_0605F5BC(short param_1,gh_ushort param_2);
extern void sc_dream_0605E0BC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
extern void sc_dream_0605E138(void);
extern void sc_dream_0605E2B8(void);
extern void sc_dream_0605E3D8(void);
extern void sc_dream_0605E424(void);
extern void sc_d_san_0605F0B4(void);
extern void sc_d_san_0605F32C(void);
extern void sc_ending_0605EBE4(void);
extern void sc_ending_0605ECCC(gh_uint param_1);
extern int sc_ending_0605ED00(int param_1);
extern int sc_ending_0605ED74(int param_1,int param_2,int param_3);
extern gh_dword sc_ending_0605EE34(int param_1);
extern void sc_ending_0605EF18(int param_1,char param_2);
extern void sc_epilog_0605E06C(gh_undefined2 *param_1,short param_2,short param_3,gh_uint param_4,gh_uint param_5, int param_6,gh_ushort param_7);
extern void sc_epilog_0605E130(int param_1,int param_2);
extern void sc_epilog_0605E144(void);
extern void sc_epilog_0605E178(int param_1,int param_2,int param_3,int param_4);
extern void sc_epilog_0605E2A4(int param_1,int param_2,int param_3,int param_4);
extern void sc_epilog_0605E418(void);
extern void sc_epilog_0605E4E8(void);
extern void sc_epilog_0605E85C(void);
extern int sc_fnka6_0605E330(void);
extern gh_undefined4 sc_fnka6_0605E3C8(void);
extern void sc_futto_06061EF8(int *param_1,int param_2);
extern gh_undefined4 sc_glrm01_0605EED0(void);
extern void sc_hnend2_0605E938(void);
extern void sc_hnend2_0605EC60(void);
extern gh_undefined4 sc_hnend2_0605F058(void);
extern void sc_hnend2_060600B8(void);
extern void sc_hnend2_06060348(void);
extern void sc_hnend2_06060448(void);
extern void sc_hnend2_060605C4(void);
extern int sc_hnko00_06060C48(void);
extern void sc_hnko00_06060D00(gh_undefined4 param_1,gh_uint param_2);
extern void sc_hnko00_06060D94(void);
extern int sc_hnsnop_0605F8C8(void);
extern gh_undefined4 sc_lemon_0605EF04(void);
extern gh_undefined4 sc_mayain_0605E06C(void);
extern gh_undefined4 sc_mayain_0605E084(void);
extern gh_undefined4 sc_mayain_0605E09C(void);
extern gh_undefined4 sc_mayain_0605E0CC(void);
extern gh_undefined4 sc_mayain_0605E0E4(void);
extern gh_undefined4 sc_opmov_0605E078(gh_undefined2 *param_1,short param_2,short param_3,gh_uint param_4,gh_uint param_5,int param_6, gh_ushort param_7);
extern void sc_opmov_0605E144(void);
extern int sc_sample_0605E078(void);
extern void sc_sample_0605F328(void);
extern gh_bool sc_sample_0605F42C(int param_1,int param_2,int param_3,int param_4,int param_5,gh_undefined4 param_6, gh_undefined4 param_7,int param_8);
extern gh_bool sc_sample_0605F5B4(int param_1);
extern void sc_sample_0605F610(int *param_1,int param_2);
extern void sc_sample_0605F7AC(void);
extern void sc_sample_0605F8C8(int *param_1,int param_2);
extern void sc_sample_0605FA4C(gh_undefined4 param_1,gh_uint param_2);
extern void sc_sample_0605FC38(void);
extern gh_undefined4 sc_sc3000_0605E06C(void);
extern gh_undefined4 sc_shop_t_06061390(int param_1,int *param_2,int param_3,gh_ushort param_4,int param_5);
extern gh_undefined4 sc_shop_t_06061478(int *param_1,int param_2,gh_undefined4 param_3);
extern int sc_shop_t_0606165C(int param_1);
extern gh_undefined4 sc_shop_t_0606172C(void);
extern gh_undefined4 sc_shop_t_06061768(gh_undefined4 param_1);
extern void sc_shop_t_06061858(int param_1,gh_uint param_2);
extern gh_undefined4 sc_shop_t_06061C20(void);
extern gh_undefined4 sc_shop_t_06061D34(int param_1,int param_2,gh_undefined4 param_3,int param_4,int param_5,gh_ushort param_6, gh_undefined4 param_7,gh_ushort param_8,int param_9);
extern int sc_shop_t_06061F84(int param_1,int param_2);

/* X1ASBRK3 0x0605E530 (S2 1 copies; x1asbrk3.c brk3_any_flag_423): 1 when one of flags 0x423-0x427 is set */
LIB(X1ASBRK3, 0x0605E530) s32 brk3_any_flag_423(void)
{
    s32 f;
    for (f = 0x423; f <= 0x427; f = (s16)(f + 1))
        if (x002_flag_test(f) == 1)
            return 1;
    return 0;
}

/* X1ASCASL 0x0605E434 (S1 1 copies; x1ascasl.c cas_read_9bc) */
LIB(X1ASCASL, 0x0605E434) s32 cas_read_9bc(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9BC); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E510 (S1 2 copies; x1ascasl.c cas_read_9c1) */
LIB(X1ASCASL, 0x0605E510) s32 cas_read_9c1(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C1); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E53C (S1 1 copies; x1ascasl.c cas_read_9c2) */
LIB(X1ASCASL, 0x0605E53C) s32 cas_read_9c2(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C2); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E568 (S1 1 copies; x1ascasl.c cas_read_9c3) */
LIB(X1ASCASL, 0x0605E568) s32 cas_read_9c3(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C3); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E594 (S1 1 copies; x1ascasl.c cas_read_9c4) */
LIB(X1ASCASL, 0x0605E594) s32 cas_read_9c4(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C4); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E5EC (S2 1 copies; x1ascasl.c cas_read_9c6) */
LIB(X1ASCASL, 0x0605E5EC) s32 cas_read_9c6(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C6); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E618 (S2 1 copies; x1ascasl.c cas_read_9c7) */
LIB(X1ASCASL, 0x0605E618) s32 cas_read_9c7(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C7); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E644 (S1 1, S2 1 copies; x1ascasl.c cas_read_9c8) */
LIB(X1ASCASL, 0x0605E644) s32 cas_read_9c8(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C8); return x002_cutscene_end(); } while (0);
}

/* X1ASCASL 0x0605E670 (S1 2, S2 1 copies; x1ascasl.c cas_read_9c9) */
LIB(X1ASCASL, 0x0605E670) s32 cas_read_9c9(void)
{ do { x002_cutscene_begin(); sc_say_random(0x9C9); return x002_cutscene_end(); } while (0);
}

/* X1BEERIN 0x0605E0EC (S2 1 copies; x1beerin.c bin_read_9b6) */
LIBSYM(X1BEERIN, 0x060604F4) extern s32 sc_say_random(s32 msg);
LIB(X1BEERIN, 0x0605E0EC) s32 bin_read_9b6(void)
{
    return sc_say_random(0x9B6);
}

/* X1BEERIN 0x0605E108 (S2 1 copies; x1beerin.c bin_read_9b7) */
LIB(X1BEERIN, 0x0605E108) s32 bin_read_9b7(void)
{
    return sc_say_random(0x9B7);
}

/* X1BEERIN 0x0605E82C (S2 2 copies; x1beerin.c bin_doors_back): the doors' facings back, each solid again (+92 = 3) and its flag cleared */
LIBSYM(X1BEERIN, 0x0605FA28) extern u32 sc_obj_get(s32 id);
LIBSYM(X1BEERIN, 0x06061FD8) extern u8 scs_beerin_06061FD8[];
LIBSYM(X1BEERIN, 0x06063560) extern u8 scs_beerin_06063560[];
LIB(X1BEERIN, 0x0605E82C) void bin_doors_back(void)
{
    s32 k;
    for (k = 0; k < 4; k++) {
        MEM16(sc_obj_get(((const s32 *)((int)((u32)&scs_beerin_06061FD8)))[k]) + 8) = ((s16 *)((int)((u32)&scs_beerin_06063560)))[k];
        MEM8(sc_obj_get(((const s32 *)((int)((u32)&scs_beerin_06061FD8)))[k]) + 92) = 3;
        x002_flag_clear(((const s32 *)((int)((u32)&scs_beerin_06061FD8 + 0x10)))[k]);
    }
}

/* X1BEERIN 0x0605E7EC (S2 2 copies; x1beerin.c bin_doors_keep, by hand 10 Nov 2026 under the name lib_town3.c's
 * LIBSYM gives that address): header slot 5, the doors' facings (object +8) kept */
LIB(X1BEERIN, 0x0605E7EC) void sc_slot5_place(void)
{
    s32 k;
    for (k = 0; k < 4; k++)
        ((s16 *)scs_beerin_06063560)[k] = MEM16(sc_obj_get(((const s32 *)scs_beerin_06061FD8)[k]) + 8);
}

/* X1BTL303 0x06062190 (S1 3 copies; x1btl303.c btl303_gate_flags): the gate number in flags 0x24A-0x24D: read (get 1), else written from v (0) */
LIB(X1BTL303, 0x06062190) s32 btl303_gate_flags(s32 get, s32 v)
{
    s32 g = 0;
    v = (s16)v;
    if ((s16)get == 1) {
        if (x002_flag_test(0x24A))
            g = 1;
        if (x002_flag_test(0x24B))
            g |= 2;
        if (x002_flag_test(0x24C))
            g |= 4;
        if (x002_flag_test(0x24D))
            g |= 8;
        return g;
    }
    (v & 1 ? x002_flag_set : x002_flag_clear)(0x24A);
    (v & 2 ? x002_flag_set : x002_flag_clear)(0x24B);
    (v & 4 ? x002_flag_set : x002_flag_clear)(0x24C);
    (v & 8 ? x002_flag_set : x002_flag_clear)(0x24D);
    return 0;
}

/* X1BTL305 0x06060170 (S2 2 copies; x1btl305.c b305_light_back): the light's 32 Gouraud colours put back from the map's table, applied for a frame (flag 0x111) */
LIBSYM(X1BTL305, 0x060668F0) extern u8 scs_btl305_060668F0[];
LIB(X1BTL305, 0x06060170) void b305_light_back(void)
{
    u16 *light = (u16 *)CALLF(0x06043E5C, u8 *, (void))();
    s32 k;
    u16 c;
    for (k = 0; k <= 31; k++, light++) {
        c = (*(u16 **)(MEM32(((int)((u32)&scs_btl305_060668F0))) + 4))[k];
        light[0x26 / 2] = c;
        CALLF(0x06043E20, void, (s32, u32))((s16)k, c);
    }
    x002_flag_set(0x111);
    x022_wait(1);
    x002_flag_clear(0x111);
}

/* X1BTL310 0x0605FB0C (S1 2, S2 3 copies; x1btl310.c btl310_unit_mark): a unit's sprite marked (draw mode 0x42C, the mark texture at slot / 8) or not (0x428, none) */
LIB(X1BTL310, 0x0605FB0C) void btl310_unit_mark(s32 unit, s32 on, s32 slot)
{
    u8 *o = x007_unit_obj(unit), *s;
    if (!o || o[92] != 1)
        return;
    s = (u8 *)MEM32(o + 88);
    if (on) {
        MEM16(s + 4) = 0x42C;
        MEM16(s + 28) = slot / 8;
    } else {
        MEM16(s + 4) = 0x428;
        MEM16(s + 28) = 0xFFFF;
    }
}

/* X1BTL316 0x0605E8D8 (S2 1 copies; x1btl316.c s316_line_9bd): message 0x9BD */
LIB(X1BTL316, 0x0605E8D8) void s316_line_9bd(void)
{
    x002_cutscene_begin();
    MEM32(0x06023B04) = 0x9BD;
    x022_say(-1, 0x80);
    x002_cutscene_end();
}

/* X1BTL317 0x06062888 (S1 4 copies; x1btl317.c s317_slots): a group's placement slots (its count, then 52-byte slots from +10) */
LIBSYM(X1BTL317, 0x06062858) extern s32 sc_unit_remap5(s32 unit);
LIBSYM(X1BTL317, 0x06065C78) extern u8 scs_btl317_06065C78[];
LIB(X1BTL317, 0x06062888) s32 s317_slots(s16 group)
{
    u32 t = MEM32(((int)((u32)&scs_btl317_06065C78)));
    return *(u32 *)(t + sc_unit_remap5(group) * 4 - 4);
}

/* X1BTL318 0x0605EBD8 (S1 1 copies; x1btl318.c s318_sound): flag 0x11A, sound 0xF0 */
LIB(X1BTL318, 0x0605EBD8) s32 s318_sound(void)
{
    x002_flag_set(0x11A);
    s1st_sound_cmd(0xF0);
    return 0;
}

/* X1BTL320 0x0605E59C (S2 1 copies; x1btl320.c face_step): an object's callback: its angle (+8) turns toward +104 by 0x1000 at most a frame */
LIB(X1BTL320, 0x0605E59C) s32 face_step(u8 *o)
{
    s16 d = MEM16(o + 104) - MEM16(o + 8);
    if (d) {
        if (d > 0x1000)
            d = 0x1000;
        if (d < -0x1000)
            d = -0x1000;
        MEM16(o + 8) += d;
    }
    return 0;
}

/* X1BTL329 0x06061B24 (PD 5 copies; x1btl329.c range_mark): a range-map cell (64 x 64) still 0xFF marked 2 */
LIB(X1BTL329, 0x06061B24) void range_mark(u8 *range, s32 x, s32 y)
{
    u8 *p = range + (s16)y * 64 + (s16)x;
    if (*p == 0xFF)
        *p = 2;
}

/* X1BTL330 0x0606210C (PD 1 copies; x1btl330.c monsters_boost): every monster (0x80-0xBB): +5 set to 0xFF; one on the field on the enemy side of this front loses its held item
 * (+0x4A, +0x4C) and gains 12 levels, its record recalculated. Returns 1 (the loop's last test) */
LIB(X1BTL330, 0x0606210C) s32 sc_btl330_0606210C(void)
{
    s32 k;
    u8 *rec;
    for (k = 0; k <= 59; k = (s16)(k + 1)) {
        rec = CALLF(0x0602A084, u8 *, (s32))(k + 0x80);
        rec[5] = 0xFF;
        if (rec[0x97] == 1 && rec[0x98] == ((u8 *)MEM32(0x0602A054))[0x101] && rec[0x99] == 1) {
            *(u16 *)(rec + 0x4A) = 0;
            *(u16 *)(rec + 0x4C) = 0;
            rec[0x13] += 12;
            CALLF(0x0602A1B0, s32, (s32))(k + 0x80);
        }
    }
    return 1;
}

/* X1BUBBLE 0x0605E494 (S2 1 copies; x1bubble.c f_0605E494) */
LIBSYM(X1BUBBLE, 0x06062558) extern u8 scs_bubble_06062558[];
LIB(X1BUBBLE, 0x0605E494) void sc_bubble_0605E494(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((int)((u32)&scs_bubble_06062558)))(0x995);
  x002_cutscene_end();
  return;
}

/* X1BUBBLE 0x0605E51C (S2 12 copies; x1bubble.c f_0605E51C) */
LIBSYM(X1BUBBLE, 0x060621B4) extern u8 scs_bubble_060621B4[];
LIB(X1BUBBLE, 0x0605E51C) void sc_bubble_0605E51C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((int)((u32)&scs_bubble_060621B4)))(1,0xffffffff);
  x002_cutscene_end();
  return;
}

/* X1DLMANT 0x0605F5BC (S2 3 copies; x1dlmant.c f_0605F5BC) */
LIB(X1DLMANT, 0x0605F5BC) int sc_dlmant_0605F5BC(short param_1,gh_ushort param_2)
{
  int iVar1;
  int iVar2;
  iVar1 = x002_get_unit_record((int)param_1);
  iVar2 = 0;
  do {
    if (param_2 == (*(gh_ushort *)(iVar2 * 2 + iVar1 + 0x30) & 0x1ff)) {
      return iVar2;
    }
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 4);
  return -1;
}

/* X1DREAM 0x0605E0BC (PD 2, S1 1, S2 1 copies; x1dream.c f_0605E0BC) */
LIB(X1DREAM, 0x0605E0BC) void sc_dream_0605E0BC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  iVar4 = 0;
  if (0 < param_6) {
    do {
      iVar3 = 0;
      if (0 < param_5) {
        do {
          iVar1 = param_3 + iVar3;
          iVar2 = param_1 + iVar3;
          iVar3 = iVar3 + 1;
          *(gh_undefined2 *)((param_4 + iVar4) * 0x80 + iVar1 * 2 + 0x25e5c000U) =
               *(gh_undefined2 *)(iVar2 * 2 + 0x25e5c000U + (param_2 + iVar4) * 0x80);
        } while (iVar3 < param_5);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < param_6);
  }
  return;
}

/* X1DREAM 0x0605E138 (PD 2, S1 1, S2 1 copies; x1dream.c f_0605E138) */
LIBSYM(X1DREAM, 0x06061CFC) extern u8 scs_dream_06061CFC[];
LIB(X1DREAM, 0x0605E138) void sc_dream_0605E138(void)
{
  int iVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  x002_flag_set(0x108);
  x002_flag_set(0x10c);
  x002_flag_clear(0x10d);
  uVar2 = (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x2C))) + 1;
  uVar3 = uVar2;
  if ((int)uVar2 < 0) {
    uVar3 = (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x2C))) + 4;
  }
  uVar3 = uVar3 >> 1 & 0x1e;
  (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x2C))) = uVar2;
  sc_dream_0605E0BC((int)(char)(&(*(volatile u8 *)((int)((u32)&scs_dream_06061CFC + 0xC))))[uVar3],(int)*(char *)(uVar3 + ((int)((u32)&scs_dream_06061CFC + 0xD))),0x11,9,5,4);
  (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x50))) = (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x50))) + 1;
  uVar3 = (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x50))) + (((*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x50))) & 0x80000000) != 0) & 0x1e;
  sc_dream_0605E0BC((int)(char)(&(*(volatile u8 *)((int)((u32)&scs_dream_06061CFC + 0x30))))[uVar3],(int)*(char *)(uVar3 + ((int)((u32)&scs_dream_06061CFC + 0x31))),0x1f,10,3,3);
  (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) = (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) + -1;
  if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) < 0) {
    iVar1 = s1st_rand_n(0x5a);
    (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) = iVar1 + 0x1e;
  }
  (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC))) = 0;
  iVar1 = 0;
  if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) < 4) {
    iVar1 = 2;
  }
  if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) < 3) {
    iVar1 = 4;
  }
  if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x60))) < 1) {
    iVar1 = 2;
  }
  if ((*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x4))) != 0) {
    iVar1 = 4;
  }
  sc_dream_0605E0BC((int)*(char *)(iVar1 + ((int)((u32)&scs_dream_06061CFC + 0x54))),(int)*(char *)(iVar1 + ((int)((u32)&scs_dream_06061CFC + 0x55))),0x1a,0xc,4,2);
  if ((*(volatile u32 *)0x06023ADC) != 0) {
    iVar1 = 0;
    if ((*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x8))) == 0) goto LAB_0605e24a;
    (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C))) = (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C))) + -1;
    if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C))) < 0) {
      iVar1 = s1st_rand_n(5);
      (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C))) = iVar1 + 7;
    }
    iVar1 = 2;
    if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C))) < 9) {
      iVar1 = 4;
    }
    if ((*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C))) < 6) {
      iVar1 = 2;
    }
    if (2 < (*(volatile int *)((int)((u32)&scs_dream_06061CFC + 0x6C)))) goto LAB_0605e24a;
  }
  iVar1 = 0;
LAB_0605e24a:
  sc_dream_0605E0BC((int)(char)(&(*(volatile u8 *)((int)((u32)&scs_dream_06061CFC + 0x64))))[iVar1],(int)*(char *)(iVar1 + ((int)((u32)&scs_dream_06061CFC + 0x65))),0x19,0xe,5,5);
  return;
}

/* X1DREAM 0x0605E2B8 (PD 2, S1 1, S2 1 copies; x1dream.c f_0605E2B8) */
LIBSYM(X1DREAM, 0x06063A5C) extern u8 scs_dream_06063A5C[];
LIB(X1DREAM, 0x0605E2B8) void sc_dream_0605E2B8(void)
{
  u32 pipe_frame[15]; /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  short *psVar3;
  int iVar4;
  gh_word wVar5;
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
  (*(gh_dword *)((u8 *)pipe_frame + 0xC)) = 0x10000;
  iVar4 = 0;
  wVar5 = 0x88;
  do {
    psVar3 = (short *)(iVar4 * 2 + ((int)((u32)&scs_dream_06063A5C + 0x14)));
    sVar2 = (*psVar3 - 0xa3U) - wVar5;
    *psVar3 = sVar2;
    if (((int)sVar2 + 0x4000U & 0x8000) == 0) {
      (*(volatile u16 *)((int)((u32)&scs_dream_06061CFC + 0x74))) = 0x4000;
    }
    else {
      (*(volatile u16 *)((int)((u32)&scs_dream_06061CFC + 0x74))) = 0x6000;
    }
    ((s32 (*)())0x06015676)();
    s1st_slTranslate(0xfff70000,0xffd60000,0x3000000);
    iVar1 = iVar4 * 2;
    ((s32 (*)())FN1ST(0x06009B54))((int)*(short *)(iVar1 + ((int)((u32)&scs_dream_06063A5C + 0x1C))));
    ((s32 (*)())0x06009A64)((int)*(short *)(iVar1 + ((int)((u32)&scs_dream_06063A5C + 0xC))));
    ((s32 (*)())0x06009ADC)((int)*(short *)(iVar1 + ((int)((u32)&scs_dream_06063A5C + 0x14))));
    s1st_slTranslate(0,0,*(int *)(iVar4 * 4 + ((int)((u32)&scs_dream_06063A5C + 0x28))));
    (*(volatile u16 *)((int)((u32)&scs_dream_06061CFC + 0x70))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 * 4 + ((int)((u32)&scs_dream_06063A5C)));
    ((s32 (*)())FN1ST(0x06009906))(&(*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)),((int)((u32)&scs_dream_06061CFC + 0x70)),0);
    iVar4 = iVar4 + 1;
    ((s32 (*)())0x06015650)();
    wVar5 = wVar5 + 0x88;
  } while (iVar4 < 3);
  return;
}

/* X1DREAM 0x0605E3D8 (PD 3, S1 1, S2 1 copies; x1dream.c f_0605E3D8). OPT_STRIP_DEBUG: each copy's file does not register
 * its task (the scene C beside the s1st_task_add; a library can't be rebuilt for a switch by the S3 recipe) */
LIB(X1DREAM, 0x0605E3D8) void sc_dream_0605E3D8(void)
{
  if (((*(volatile u8 *)0x06023A1E) == '\0') && ((*(volatile u16 *)0x060214BA) == 0x150)) {
    (*(volatile u8 *)0x06023A1E) = '\x01';
    (*(volatile u8 *)0x06023AC2) = 1;
    ((s32 (*)())FN1ST(0x06009D0C))(3,6);
    s1st_sound_cmd(0x246);
  }
  return;
}

/* X1DREAM 0x0605E424 (PD 1, S1 1, S2 1 copies; x1dream.c f_0605E424) */
LIB(X1DREAM, 0x0605E424) void sc_dream_0605E424(void)
{
  int iVar1;
  (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x7C))) = (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x7C))) + -1;
  if ((*(volatile s32 *)((int)((u32)&scs_dream_06061CFC + 0x7C))) < 1) {
    iVar1 = s1st_rand_n(2);
    if (iVar1 < 1) {
      x022_actor_set_anim(0x3f,3);
      iVar1 = 3;
    }
    else {
      x022_actor_set_anim(0x3f,5);
      iVar1 = 5;
    }
    x022_actor_set_anim(0x40,iVar1);
    iVar1 = s1st_rand_n(0x96);
    (*(volatile u32 *)((int)((u32)&scs_dream_06061CFC + 0x7C))) = iVar1 + 0x96;
  }
  return;
}

/* X1D_SAN 0x0605F0B4 (S2 2 copies; x1d_san.c f_0605F0B4) */
LIBSYM(X1D_SAN, 0x0605ED8C) extern u8 scs_d_san_0605ED8C[];
LIBSYM(X1D_SAN, 0x060636A0) extern u8 scs_d_san_060636A0[];
/* two more variables near it, each named (10 Nov 2026): S2's two copies (X1AT_BTL, X1BTL228) keep them at other
 * distances from it (+0x30 and +0x6C where X1D_SAN has +0x40 and +0x70), so one name with offsets left them original */
LIBSYM(X1D_SAN, 0x060636E0) extern u8 scs_d_san_060636E0[];
LIBSYM(X1D_SAN, 0x06063710) extern u8 scs_d_san_06063710[];
LIB(X1D_SAN, 0x0605F0B4) void sc_d_san_0605F0B4(void)
{
  u32 pipe_frame[19]; /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_dword a0;
  short *psVar3;
  gh_dword a0_00;
  sc_d_san_0605F32C();
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    ((s32 (*)())0x06043D84)();
  }
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  a0_00 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      if (((int *)((u8 *)pipe_frame + 0x0))[0] < (int)(*(volatile u16 *)((int)((u32)&scs_d_san_06063710))) << 0x10) {
        a0 = ((int)((u32)&scs_d_san_060636A0));
      }
      else {
        a0 = ((int)((u32)&scs_d_san_060636E0));
      }
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000);
      if (-1 < iVar2) {
        ((s32 (*)())((int)((u32)&scs_d_san_0605ED8C)))(((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        ((s32 (*)())FN1ST(0x06015740))(a0_00);
      }
    }
    a0_00 = a0_00 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < X006_N);
  return;
}

/* X1D_SAN 0x0605F32C (called by name by one that has copies; x1d_san.c f_0605F32C) */
LIBSYM(X1D_SAN, 0x06062364) extern u8 scs_d_san_06062364[];
LIB(X1D_SAN, 0x0605F32C) void sc_d_san_0605F32C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ((s32 (*)())0x06043E5C)();
  ((s32 (*)())0x06015620)();
  iVar1 = (*(volatile u32 *)((int)((u32)&scs_d_san_060636A0 + 0x30)));
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile u16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((int)((u32)&scs_d_san_060636E0)));
  s1st_slTranslate(0x38e0000,0xffc00000,0x38e0000);
  /* the ship's roll: its own angle (+10) and the rocking, the cosine / 256 (the original: + 0xFF when negative,
     then SHC's shift helper 0x06020DFC, which leaves its result in r4). Ghidra dropped the shift's result and read
     the angle through a placeholder for r2 (the object + 10), so the ship turned over and over (seen in play at
     Destonia's port, 9 Nov 2026) */
  iVar2 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile u16 *)((int)((u32)&scs_d_san_06062364 + 0x4))));
  ((s32 (*)())FN1ST(0x06009B54))((int)(short)(*(short *)(iVar1 + 10) + iVar2 / 256));
  ((s32 (*)())0x06009ADC)((int)*(short *)(iVar1 + 8));
  ((s32 (*)())0x06009A64)((int)*(short *)(iVar1 + 6));
  s1st_slScale(*(int *)(iVar1 + 0x1c),*(int *)(iVar1 + 0x20),*(int *)(iVar1 + 0x24));
  s1st_slTranslate(0xfc720000,0x400000,0xfc720000);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((int)((u32)&scs_d_san_06062364 + 0x2))));
  iVar2 = s1st_slMulFX(iVar2,0x18000);
  iVar4 = *(int *)(iVar1 + 0x14);
  iVar3 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((int)((u32)&scs_d_san_06062364))));
  iVar3 = s1st_slMulFX(iVar3,0x19999);
  s1st_slTranslate(*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x10) + iVar3,iVar2 - iVar4);
  ((s32 (*)())FN1ST(0x0600A274))(((int)((u32)&scs_d_san_060636A0)));
  ((s32 (*)())0x06015650)();
  (*(volatile u16 *)((int)((u32)&scs_d_san_06062364))) = (*(volatile u16 *)((int)((u32)&scs_d_san_06062364))) + 0x2d8;
  (*(volatile u16 *)((int)((u32)&scs_d_san_06062364 + 0x2))) = (*(volatile u16 *)((int)((u32)&scs_d_san_06062364 + 0x2))) + 0x2d8;
  (*(volatile u16 *)((int)((u32)&scs_d_san_06062364 + 0x4))) = (*(volatile u16 *)((int)((u32)&scs_d_san_06062364 + 0x4))) + 0x1b4;
  return;
}

/* X1ENDING 0x0605EBE4 (PD 1 copies; x1ending.c f_0605EBE4) */
LIBSYM(X1ENDING, 0x06061958) extern u8 scs_ending_06061958[];
LIBSYM(X1ENDING, 0x06062E7E) extern u8 scs_ending_06062E7E[];
LIBSYM(X1ENDING, 0x06063070) extern u8 scs_ending_06063070[];
/* two variables after it, each named (10 Nov 2026): the PD's X1ENDING keeps them at +0x1C and +0x24, so one name
 * with offsets left its two copies original */
LIBSYM(X1ENDING, 0x0606307C) extern u8 scs_ending_0606307C[];
LIBSYM(X1ENDING, 0x06063080) extern u8 scs_ending_06063080[];
LIB(X1ENDING, 0x0605EBE4) void sc_ending_0605EBE4(void)
{
  int iVar1;
  int iVar2;
  gh_dword a1;
  gh_uint uVar3;
  gh_uint uVar4;
  uVar3 = 0;
  a1 = 0x60c0000;
  /* the play time (frames) in minutes: the original divides by 3600 as a multiply by 0x91A2B3C5, SHC's shift
     helper 0x06020DF6 (>> 11) and the dividend's sign bit; Ghidra lost the shift and read the sign from a
     placeholder, as in S2's and S1's x1ending.c (fixed there 9 Nov 2026 morning; this copy the afternoon) */
  uVar4 = *(int *)((*(volatile u32 *)0x0602A054) + 4) / 3600;
  ((s32 (*)())FN1ST(0x06012FF8))(((int)((u32)&scs_ending_06061958)),a1);
  iVar2 = 0;
  do {
    iVar1 = x002_flag_test(iVar2 + 0x300);
    if (iVar1 != 0) {
      uVar3 = uVar3 + 1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x100);
  (*(volatile u32 *)((int)((u32)&scs_ending_06063070))) = (int)(((uVar3 & 0x80000000) != 0) + uVar3) >> 1;
  (*(volatile u32 *)((int)((u32)&scs_ending_06063070 + 0x4))) = (int)uVar4 / 0x3c + ((int)uVar4 >> 0x1f) + (gh_uint)((uVar4 & 0x80000000) != 0);
  (*(volatile u32 *)((int)((u32)&scs_ending_06063070 + 0x8))) = uVar4 + (*(volatile u32 *)((int)((u32)&scs_ending_06063070 + 0x4))) * -0x3c + 100;
  if (99 < (*(volatile s32 *)((int)((u32)&scs_ending_06063070 + 0x4)))) {
    (*(volatile u32 *)((int)((u32)&scs_ending_06063070 + 0x4))) = 99;
  }
  (*(volatile u32 *)((int)((u32)&scs_ending_06063080))) = 0;
  ((s32 (*)())FN1ST(0x0601700C))(((int)((u32)&scs_ending_06062E7E)),0x25f00400,0x200);
  return;
}

/* X1ENDING 0x0605ECCC (PD 1 copies; x1ending.c f_0605ECCC) */
LIB(X1ENDING, 0x0605ECCC) void sc_ending_0605ECCC(gh_uint param_1)
{
  int iVar1;
  gh_undefined4 *puVar2;
  puVar2 = (gh_undefined4 *)((param_1 & 0xff) * 0x200 + 0x25e60000);
  iVar1 = 0;
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + 1;
    puVar2 = (gh_undefined4 *)((gh_uint)(puVar2 + 1) & 0x1ffff | 0x25e60000);
  } while (iVar1 < 0x80);
  return;
}

/* X1ENDING 0x0605ED00 (PD 1 copies; x1ending.c f_0605ED00) */
LIBSYM(X1ENDING, 0x060618E8) extern u8 scs_ending_060618E8[];
LIB(X1ENDING, 0x0605ED00) int sc_ending_0605ED00(int param_1)
{
  int iVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  if (param_1 - 0x21U < 0x5f) {
    iVar1 = 0;
    if ((param_1 == 0x41) && ((iVar1 = -1, (*(volatile u32 *)((int)((u32)&scs_ending_060618E8))) == 0x59 || ((*(volatile u32 *)((int)((u32)&scs_ending_060618E8))) == 0x54)))) {
      iVar1 = -2;
    }
    iVar3 = 0;
    do {
      iVar4 = 0;
      iVar5 = 0;
      pcVar2 = (char *)((param_1 + -0x20) * 0x100 + 0x60c0000U + iVar3);
      do {
        if (*pcVar2 != '\0') {
          iVar4 = iVar4 + 1;
        }
        iVar5 = iVar5 + 1;
        pcVar2 = pcVar2 + 0x10;
      } while (iVar5 < 0x10);
      iVar3 = iVar3 + 1;
      (*(volatile u32 *)((int)((u32)&scs_ending_060618E8))) = param_1;
    } while ((iVar4 != 0) && (iVar1 = iVar1 + 1, iVar3 < 0x10));
  }
  else {
    iVar1 = 10;
  }
  return iVar1;
}

/* X1ENDING 0x0605ED74 (PD 1 copies; x1ending.c f_0605ED74) */
LIB(X1ENDING, 0x0605ED74) int sc_ending_0605ED74(int param_1,int param_2,int param_3)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_uint uVar5;
  char *pcVar6;
  int iVar7;
  if (param_3 - 0x21U < 0x5f) {
    iVar1 = 0;
    iVar3 = param_1;
    if (param_3 == 0x41) {
      iVar3 = param_1 + -1;
      iVar1 = -1;
      if (((*(volatile u32 *)((int)((u32)&scs_ending_060618E8 + 0x4))) == 0x59) || ((*(volatile u32 *)((int)((u32)&scs_ending_060618E8 + 0x4))) == 0x54)) {
        iVar3 = param_1 + -2;
        iVar1 = -2;
      }
    }
    iVar7 = 0;
    (*(volatile u32 *)((int)((u32)&scs_ending_060618E8 + 0x4))) = param_3;
    do {
      iVar2 = 0;
      iVar4 = 0;
      uVar5 = param_2 * 0x200 + iVar3 + 0x25e60000U + iVar7;
      pcVar6 = (char *)((param_3 + -0x20) * 0x100 + 0x60c0000U + iVar7);
      do {
        if (*pcVar6 != '\0') {
          *(char *)(uVar5 & 0x1ffff | 0x25e60000) = *pcVar6;
          iVar2 = iVar2 + 1;
        }
        uVar5 = uVar5 + 0x200;
        iVar4 = iVar4 + 1;
        pcVar6 = pcVar6 + 0x10;
      } while (iVar4 < 0x10);
      iVar7 = iVar7 + 1;
    } while ((iVar2 != 0) && (iVar1 = iVar1 + 1, iVar7 < 0x10));
  }
  else {
    iVar1 = 10;
  }
  return iVar1;
}

/* X1ENDING 0x0605EE34 (PD 1, S1 1, S2 1 copies; x1ending.c f_0605EE34) */
LIBSYM(X1ENDING, 0x0605EE30) extern u8 scs_ending_0605EE30[];
LIB(X1ENDING, 0x0605EE34) gh_dword sc_ending_0605EE34(int param_1)
{
  s32 r;
  u8 c0;
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x42))) = (*(volatile u8 *)((int)((u32)&scs_ending_0605EE30)));
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x43))) = (*(volatile u8 *)((int)((u32)&scs_ending_0605EE30 + 0x1)));
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x44))) = (*(volatile u8 *)((int)((u32)&scs_ending_0605EE30 + 0x2)));
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x45))) = (*(volatile u8 *)((int)((u32)&scs_ending_0605EE30 + 0x3)));
  c0 = (*(volatile u8 *)((int)((u32)&scs_ending_0605EE30)));
  r = param_1 - (param_1 / 1000) * 1000;
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x42))) = c0 + r / 100;
  r = param_1 - (param_1 / 100) * 100;
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x43))) = (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x43))) + r / 10;
  (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x44))) = (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x44))) + (param_1 - (param_1 / 10) * 10);
  if (((*(volatile s8 *)((int)((u32)&scs_ending_06062E7E + 0x42))) == '0') && ((*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x42))) = ' ', (*(volatile s8 *)((int)((u32)&scs_ending_06062E7E + 0x43))) == '0')) {
    (*(volatile u8 *)((int)((u32)&scs_ending_06062E7E + 0x43))) = ' ';
  }
  return ((int)((u32)&scs_ending_06062E7E + 0x42));
}

/* X1ENDING 0x0605EF18 (PD 1 copies; x1ending.c f_0605EF18) */
LIBSYM(X1ENDING, 0x0605F09C) extern u8 scs_ending_0605F09C[];
LIBSYM(X1ENDING, 0x0606083C) extern u8 scs_ending_0606083C[];
LIBSYM(X1ENDING, 0x060618DC) extern u8 scs_ending_060618DC[];
LIB(X1ENDING, 0x0605EF18) void sc_ending_0605EF18(int param_1,char param_2)
{
  int iVar1;
  int iVar2;
  char *pcVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  iVar2 = param_1 * 4;
  pcVar3 = *(char **)(iVar2 + ((unsigned)((u32)&scs_ending_0606083C)));
  iVar6 = 0;
  if (*pcVar3 == '*') {
    s1st_task_remove(((int)((u32)&scs_ending_0605F09C)));
    (*(volatile u32 *)((int)((u32)&scs_ending_0606307C))) = 1;
  }
  else {
    iVar5 = 0;
    if (*pcVar3 == '%') {
      iVar5 = 4;
      (*(volatile u32 *)((int)((u32)&scs_ending_060618DC))) = (pcVar3[1] + -0x30) * 100 + (pcVar3[2] + -0x30) * 10 + -0x30 + (int)pcVar3[3];
    }
    cVar4 = *(char *)(iVar5 + *(int *)(iVar2 + ((unsigned)((u32)&scs_ending_0606083C))));
    while (cVar4 != '\0') {
      iVar1 = (int)*(char *)(iVar5 + *(int *)(iVar2 + ((int)((u32)&scs_ending_0606083C))));
      if (iVar1 == 0x5e) {
        iVar6 = iVar6 + -0x20;
      }
      else {
        iVar1 = sc_ending_0605ED00(iVar1);
        iVar6 = iVar6 + iVar1;
      }
      iVar5 = iVar5 + 1;
      cVar4 = *(char *)(iVar5 + *(int *)(iVar2 + ((int)((u32)&scs_ending_0606083C))));
    }
    iVar6 = (int)((0x140U - iVar6) + (gh_uint)((0x140U - iVar6 & 0x80000000) != 0)) >> 1;
    iVar2 = 0;
    cVar4 = **(char **)(param_1 * 4 + ((int)((u32)&scs_ending_0606083C)));
    while (cVar4 != '\0') {
      iVar5 = (int)*(char *)(iVar2 + *(int *)(param_1 * 4 + ((int)((u32)&scs_ending_0606083C))));
      if (iVar5 == 0x23) {
        pcVar3 = (char *)((s32 (*)())((int)((u32)&sc_ending_0605EE34)))(*(gh_undefined4 *)((*(volatile u32 *)((int)((u32)&scs_ending_06063080))) * 4 + ((int)((u32)&scs_ending_06063070))));
        if ((*(volatile u32 *)((int)((u32)&scs_ending_06063080))) == 2) {
          pcVar3 = pcVar3 + 1;
        }
        cVar4 = *pcVar3;
        while (cVar4 != '\0') {
          iVar5 = sc_ending_0605ED74(iVar6,param_2 + -0x11,(int)cVar4);
          pcVar3 = pcVar3 + 1;
          iVar6 = iVar6 + iVar5;
          cVar4 = *pcVar3;
        }
        (*(volatile u32 *)((int)((u32)&scs_ending_06063080))) = (*(volatile u32 *)((int)((u32)&scs_ending_06063080))) + 1;
      }
      else if (iVar5 == 0x5e) {
        iVar6 = iVar6 + -0x20;
      }
      else {
        iVar5 = sc_ending_0605ED74(iVar6,param_2 + -0x11,iVar5);
        iVar6 = iVar6 + iVar5;
      }
      iVar2 = iVar2 + 1;
      cVar4 = *(char *)(iVar2 + *(int *)(param_1 * 4 + ((int)((u32)&scs_ending_0606083C))));
    }
  }
  return;
}

/* X1EPILOG 0x0605E06C (PD 1 copies; x1epilog.c f_0605E06C) */
LIB(X1EPILOG, 0x0605E06C) void sc_epilog_0605E06C(gh_undefined2 *param_1,short param_2,short param_3,gh_uint param_4,gh_uint param_5, int param_6,gh_ushort param_7)
{
  short sVar1;
  gh_uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  if (param_6 < 0) {
    param_6 = param_6 + 7;
  }
  param_1[4] = (short)(param_6 >> 3);
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (gh_ushort)(((int)uVar2 >> 3) << 8) | (gh_ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  param_3 = param_3 + sVar1;
  param_1[0xb] = param_3;
  param_1[0xc] = sVar4;
  param_1[0xd] = param_3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return;
}

/* X1EPILOG 0x0605E130 (PD 1 copies; x1epilog.c f_0605E130) */
LIB(X1EPILOG, 0x0605E130) void sc_epilog_0605E130(int param_1,int param_2)
{
  if (param_2 < 0) {
    param_2 = param_2 + 7;
  }
  *(short *)(param_1 + 8) = (short)(param_2 >> 3);
  return;
}

/* X1EPILOG 0x0605E144 (PD 2 copies; x1epilog.c f_0605E144) */
LIBSYM(X1EPILOG, 0x0605FF4C) extern u8 scs_epilog_0605FF4C[];
/* the variables after it, each named (10 Nov 2026): the PD's X1EPILOG keeps the one at +0x94 at +0xA4, its
 * X1MOVSEL the one at +0x98 elsewhere entirely, so one name with offsets left those copies original */
LIBSYM(X1EPILOG, 0x0605FFE0) extern u8 scs_epilog_0605FFE0[];
LIBSYM(X1EPILOG, 0x0605FFE4) extern u8 scs_epilog_0605FFE4[];
LIBSYM(X1EPILOG, 0x06060000) extern u8 scs_epilog_06060000[];
LIBSYM(X1EPILOG, 0x0606000C) extern u8 scs_epilog_0606000C[];
LIBSYM(X1EPILOG, 0x06060014) extern u8 scs_epilog_06060014[];
LIB(X1EPILOG, 0x0605E144) void sc_epilog_0605E144(void)
{
  if ((*(volatile u32 *)((int)((u32)&scs_epilog_0605FFE4))) != 0) {
    ((s32 (*)())FN1ST(0x06005544))(((int)((u32)&scs_epilog_0605FF4C)),(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  return;
}

/* X1EPILOG 0x0605E178 (PD 1 copies; x1epilog.c f_0605E178) */
LIBSYM(X1EPILOG, 0x0605F854) extern u8 scs_epilog_0605F854[];
LIBSYM(X1EPILOG, 0x0605F954) extern u8 scs_epilog_0605F954[];
LIBSYM(X1EPILOG, 0x0605FB8C) extern u8 scs_epilog_0605FB8C[];
LIB(X1EPILOG, 0x0605E178) void sc_epilog_0605E178(int param_1,int param_2,int param_3,int param_4)
{
  gh_uint uVar1;
  gh_dword *pdVar2;
  gh_uint uVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int iVar9 = param_4;
  pdVar2 = (gh_dword *)((int)((u32)&scs_epilog_0605FB8C));
  iVar4 = 0;
  do {
    *pdVar2 = 0x2800000;
    iVar4 = iVar4 + 1;
    pdVar2 = pdVar2 + 1;
  } while (iVar4 < 0xf0);
  uVar1 = s1st_rand16();
  iVar4 = 0x78 - param_1;
  uVar1 = uVar1 & 0xff;
  if (iVar4 < 0) {
    iVar8 = -iVar4;
    iVar4 = 0;
  }
  else {
    iVar8 = 0;
  }
  iVar7 = param_1 * 2;
  if (0xf0 < param_1 * 2) {
    iVar7 = 0xf0;
  }
  iVar5 = 0;
  psVar6 = (short *)(iVar4 * 4 + ((int)((u32)&scs_epilog_0605FB8C)));
  if (0 < iVar7) {
    do {
      iVar4 = s1st___sdivsi3((iVar5 + iVar8) * 0x80,param_1);
      iVar4 = *(short *)(iVar4 * 2 + ((int)((u32)&scs_epilog_0605F954))) * param_1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + 0x3f;
      }
      iVar4 = iVar4 >> 6;
      if (0x140 < iVar4) {
        iVar4 = 0x140;
      }
      uVar3 = uVar1 + 2;
      iVar9 = 0x140 - (*(gh_byte *)((uVar1 & 0xff) + ((int)((u32)&scs_epilog_0605F854))) >> 4);
      *psVar6 = iVar9 - (short)iVar4;
      uVar1 = uVar1 + 4;
      psVar6[1] = (*(gh_byte *)((uVar3 & 0xff) + ((int)((u32)&scs_epilog_0605F854))) >> 4) + 0x140 + (short)iVar4;
      iVar5 = iVar5 + 1;
      psVar6 = psVar6 + 2;
    } while (iVar5 < iVar7);
  }
  ((s32 (*)())FN1ST(0x0600CB1C))(0xa5e57c00,(0 < iVar7) ? param_1 : param_2,uVar1,iVar9);
  ((s32 (*)())FN1ST(0x0600CB28))(1,3);
  s1st_dma_copy(0x25e57c00,((int)((u32)&scs_epilog_0605FB8C)),0x3c0);
  return;
}

/* X1EPILOG 0x0605E2A4 (PD 1 copies; x1epilog.c f_0605E2A4) */
LIBSYM(X1EPILOG, 0x0605FB58) extern u8 scs_epilog_0605FB58[];
LIB(X1EPILOG, 0x0605E2A4) void sc_epilog_0605E2A4(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58))) = (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58))) ^ 1;
  (*(volatile u16 *)0x25F80108) = (gh_ushort)((*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58))) == 0);
  iVar1 = (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4)));
  if ((*(volatile s32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4))) < 0) {
    iVar1 = (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4))) + 3;
  }
  sc_epilog_0605E178(iVar1 >> 2,param_2,param_3,param_4);
  (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4))) = (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4))) + (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x8)));
  if (0xfe < (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4))) - 1U) {
    (*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x8))) = 0;
  }
  s1st_debug_print_dec((*(volatile u32 *)((int)((u32)&scs_epilog_0605FB58 + 0x4))),10,10);
  return;
}

/* X1EPILOG 0x0605E418 (PD 2 copies; x1epilog.c f_0605E418) */
LIB(X1EPILOG, 0x0605E418) void sc_epilog_0605E418(void)
{
  int iVar1;
  s1st_set_sys_byte(-7,0x1f);
  iVar1 = 0;
  sc_epilog_0605E130(((int)((u32)&scs_epilog_0605FF4C)),(*(volatile u32 *)((int)((u32)&scs_epilog_0605FFE0))));
  (*(volatile u32 *)((int)((u32)&scs_epilog_0605FFE4))) = 1;
  s1st_wait_frames(1);
  do {
    s1st_set_sys_byte(-7,0x1fU - iVar1 & 0xffff);
    s1st_wait_frames(2);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  return;
}

/* X1EPILOG 0x0605E4E8 (PD 1 copies; x1epilog.c f_0605E4E8) */
LIB(X1EPILOG, 0x0605E4E8) void sc_epilog_0605E4E8(void)
{
  int iVar1;
  iVar1 = 0;
  do {
    s1st_set_sys_byte(-7,iVar1 + 8U & 0xffff);
    s1st_wait_frames(2);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x18);
  (*(volatile u32 *)((int)((u32)&scs_epilog_0605FFE4))) = 0;
  return;
}

/* X1EPILOG 0x0605E85C (PD 1 copies; x1epilog.c f_0605E85C) */
LIBSYM(X1EPILOG, 0x0605F230) extern u8 scs_epilog_0605F230[];
LIBSYM(X1EPILOG, 0x0605F2B0) extern s32 scs_epilog_0605F2B0();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIB(X1EPILOG, 0x0605E85C) void sc_epilog_0605E85C(void)
{
  (*(u8 *volatile *)((int)((u32)&scs_epilog_06060014))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((((int)(char)*(*(u8 *volatile *)((int)((u32)&scs_epilog_06060014))) & 2U) == 0) || (((int)(char)*(*(u8 *volatile *)((int)((u32)&scs_epilog_06060014))) & 0x80U) != 0)) {
    (*(volatile u32 *)((int)((u32)&scs_epilog_0606000C))) = 0x29210c;
    (*(volatile u16 *)((int)((u32)&scs_epilog_06060000))) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((int)((u32)&scs_epilog_0606000C))) = 0x60a000c;
    (*(volatile u16 *)((int)((u32)&scs_epilog_06060000))) = (*(volatile u16 *)0x060A0008);
  }
  ((s32 (*)())((int)((u32)&scs_epilog_0605F230)))();
  scs_epilog_0605F2B0(((int)((u32)&scs_epilog_0605FB58 + 0x20)));
  *(*(u8 *volatile *)((int)((u32)&scs_epilog_06060014))) = *(*(u8 *volatile *)((int)((u32)&scs_epilog_06060014))) & 0xf7;
  ((s32 (*)())FN1ST(0x0600DEC0))(1);
  s1st_0A234(0,0);
  return;
}

/* X1FNKA6 0x0605E330 (S2 1 copies; x1fnka6.c f_0605E330) */
LIBSYM(X1FNKA6, 0x06060FE8) extern u8 scs_fnka6_06060FE8[];
LIB(X1FNKA6, 0x0605E330) int sc_fnka6_0605E330(void)
{
  int iVar1;
  x002_cutscene_begin();
  ((s32 (*)())((int)((u32)&scs_fnka6_06060FE8)))(0x3d,0xa22);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FNKA6 0x0605E3C8 (S2 2 copies; x1fnka6.c f_0605E3C8) */
LIBSYM(X1FNKA6, 0x06062560) extern u8 scs_fnka6_06062560[];
LIB(X1FNKA6, 0x0605E3C8) gh_undefined4 sc_fnka6_0605E3C8(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_fnka6_06062560)))(0x987);
  return uVar1;
}

/* X1FUTTO 0x06061EF8 (S1 5, S2 1 copies; x1futto.c f_06061EF8) */
LIB(X1FUTTO, 0x06061EF8) void sc_futto_06061EF8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_uint uVar4;
  int iVar5;
  int a1;
  gh_bool bVar6;
  a1 = param_1[8];
  iVar3 = param_1[9];
  if (param_2 == 0) {
    iVar2 = 0;
    bVar6 = a1 * iVar3 < 1;
    if (!bVar6) {
      do {
        iVar1 = iVar2 * 4;
        iVar2 = iVar2 + 1;
        *(gh_undefined2 *)(*param_1 + iVar1) = 0;
        *(gh_undefined2 *)(iVar1 + *param_1 + 2) = 0;
      } while (iVar2 < a1 * iVar3);
      bVar6 = a1 * iVar3 < 1;
    }
    if (!bVar6) {
      iVar2 = 0;
      do {
        iVar1 = iVar2 * 4;
        *(gh_word *)(iVar1 + param_1[5]) = 0xf5;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x300;
        if (iVar2 < a1 * 2) {
          *(gh_undefined2 *)(param_1[5] + iVar1 + 2) = 0x28;
          *(gh_word *)(iVar1 + param_1[5]) = 0xfe;
        }
        if (a1 * (iVar3 + -1) <= iVar2) {
          *(gh_undefined2 *)(param_1[5] + iVar1 + 2) = 10;
          *(gh_undefined2 *)(iVar1 + param_1[5]) = 0x28;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < a1 * iVar3);
    }
  }
  else {
    iVar3 = 0;
    do {
      iVar2 = s1st___sdivsi3(param_2 * 2,a1);
      uVar4 = (param_2 * 2 - iVar2 * a1) + a1;
      iVar2 = s1st_rand16();
      iVar5 = uVar4 * 4;
      *(gh_ushort *)(iVar5 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      iVar1 = (uVar4 ^ 1) * 4;
      *(gh_ushort *)(iVar1 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar5) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
      iVar2 = s1st_rand16();
      iVar3 = iVar3 + 1;
      *(gh_ushort *)(*param_1 + iVar1) = ((gh_ushort)iVar2 & 0xf) * 0x40 + 0x1080;
    } while (iVar3 < 1);
  }
  return;
}

/* X1GLRM01 0x0605EED0 (S2 1 copies; x1glrm01.c f_0605EED0) */
LIBSYM(X1GLRM01, 0x0605F27C) extern u8 scs_glrm01_0605F27C[];
LIB(X1GLRM01, 0x0605EED0) gh_undefined4 sc_glrm01_0605EED0(void)
{
  ((s32 (*)())((int)((u32)&scs_glrm01_0605F27C)))((int)(char)*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  return 0;
}

/* X1HNEND2 0x0605E938 (S2 1 copies; x1hnend2.c f_0605E938) */
LIBSYM(X1HNEND2, 0x0605FD88) extern u8 scs_hnend2_0605FD88[];
LIBSYM(X1HNEND2, 0x06063F20) extern u8 scs_hnend2_06063F20[];
LIB(X1HNEND2, 0x0605E938) void sc_hnend2_0605E938(void)
{
  int iVar1;
  gh_uint uVar2;
  gh_undefined1 uVar3;
  if ((*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20))) < 0x10f) {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x2c);
    uVar3 = 0;
  }
  else {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x2c);
    uVar3 = 3;
  }
  *(gh_undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x4))) < 0x10f) {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x2b);
    uVar3 = 0;
  }
  else {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x2b);
    uVar3 = 3;
  }
  *(gh_undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x8))) < 0x10f) {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x2a);
    uVar3 = 0;
  }
  else {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x2a);
    uVar3 = 3;
  }
  *(gh_undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0xC))) < 0x10f) {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x29);
    uVar3 = 0;
  }
  else {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x29);
    uVar3 = 3;
  }
  *(gh_undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x10))) < 0x10f) {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x27);
    uVar3 = 0;
  }
  else {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x27);
    uVar3 = 3;
  }
  *(gh_undefined1 *)(iVar1 + 0x5c) = uVar3;
  if ((*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x14))) < 0x10f) {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x28);
    uVar3 = 0;
  }
  else {
    iVar1 = ((s32 (*)())((int)((u32)&scs_hnend2_0605FD88)))(0x28);
    uVar3 = 3;
  }
  *(gh_undefined1 *)(iVar1 + 0x5c) = uVar3;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20))) =
       (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20))) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x4))) =
       (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x4))) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x8))) =
       (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x8))) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xC))) =
       (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xC))) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x10))) =
       (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x10))) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) * -10;
  uVar2 = s1st_rand16();
  (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x14))) =
       (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x14))) +
       uVar2 + ((int)uVar2 / 10 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) * -10;
  if (300 < (*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20)))) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20))) = -300;
  }
  if (300 < (*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x4)))) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x4))) = -300;
  }
  if (300 < (*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x8)))) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x8))) = -300;
  }
  if (300 < (*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0xC)))) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xC))) = -300;
  }
  if (300 < (*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x10)))) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x10))) = -300;
  }
  if (300 < (*(volatile s32 *)((int)((u32)&scs_hnend2_06063F20 + 0x14)))) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0x14))) = -300;
  }
  return;
}

/* X1HNEND2 0x0605EC60 (S2 1 copies; x1hnend2.c f_0605EC60) */
LIB(X1HNEND2, 0x0605EC60) void sc_hnend2_0605EC60(void)
{
  int iVar1;
  gh_uint uVar2;
  int *piVar3;
  gh_uint uVar4;
  uVar4 = 0;
  do {
    iVar1 = s1st_rand_n(100);
    if (iVar1 < 3) {
      piVar3 = (int *)(uVar4 * 4 + ((int)((u32)&scs_hnend2_06063F20 + 0x70)));
      iVar1 = x022_actor_get(*piVar3);
      uVar2 = s1st_rand16();
      *(gh_uint *)(iVar1 + 0xc) =
           *(int *)(uVar4 * 4 + ((int)((u32)&scs_hnend2_06063F20 + 0x20))) +
           (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) *
                    -0x14 + -0x28) * 0x10000;
      iVar1 = x022_actor_get(*piVar3);
      *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
      iVar1 = x022_actor_get(*piVar3);
      uVar2 = s1st_rand16();
      *(gh_uint *)(iVar1 + 0x10) =
           -(uVar2 + ((int)uVar2 / 0x50 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0))
                     * -0x50) - 0x960000;
      iVar1 = x022_actor_get(*piVar3);
      *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
      x022_actor_set_anim(*piVar3,1);
    }
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x14);
  return;
}

/* X1HNEND2 0x0605F058 (S2 1 copies; x1hnend2.c f_0605F058) */
LIBSYM(X1HNEND2, 0x0605F9F4) extern u8 scs_hnend2_0605F9F4[];
LIBSYM(X1HNEND2, 0x0605FA74) extern s32 scs_hnend2_0605FA74();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIBSYM(X1HNEND2, 0x060614DC) extern u8 scs_hnend2_060614DC[];
LIBSYM(X1HNEND2, 0x06062E74) extern u8 scs_hnend2_06062E74[];
LIB(X1HNEND2, 0x0605F058) gh_undefined4 sc_hnend2_0605F058(void)
{
  gh_undefined4 pipe_r0;
  (*(char *volatile *)((int)((u32)&scs_hnend2_06063F20 + 0xD8))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((int)((u32)&scs_hnend2_06063F20 + 0xD8))) & 2U) == 0) || (((int)*(*(char *volatile *)((int)((u32)&scs_hnend2_06063F20 + 0xD8))) & 0x80U) != 0)) {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD4))) = 0x29210c;
    (*(volatile u16 *)((int)((u32)&scs_hnend2_06063F20 + 0xD0))) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD4))) = 0x60a000c;
    (*(volatile u16 *)((int)((u32)&scs_hnend2_06063F20 + 0xD0))) = (*(volatile u16 *)0x060A0008);
  }
  ((s32 (*)())((int)((u32)&scs_hnend2_0605F9F4)))();
  scs_hnend2_0605FA74(((int)((u32)&scs_hnend2_06062E74)));
  ((s32 (*)())0x06043D24)(((int)((u32)&scs_hnend2_06062E74 + 0xD4)));
  ((s32 (*)())((int)((u32)&scs_hnend2_060614DC)))();
  pipe_r0 = ((s32 (*)())((s32 (*)())FN1ST(0x0600DEC0)))(1);
  return pipe_r0;
}

/* X1HNEND2 0x060600B8 (S2 1 copies; x1hnend2.c f_060600B8) */
LIBSYM(X1HNEND2, 0x06060050) extern u8 scs_hnend2_06060050[];
LIBSYM(X1HNEND2, 0x06064380) extern u8 scs_hnend2_06064380[];
LIB(X1HNEND2, 0x060600B8) void sc_hnend2_060600B8(void)
{
  u32 pipe_frame[29]; /* the stack locals at Ghidra's offsets */
  short *psVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  short sVar5;
  int *piVar6;
  gh_ushort *puVar7;
  int *piVar8;
  int *piVar9;
  short *psVar10;
  sc_hnend2_060605C4();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD8))) + 0x10) * 0x20000;
  iVar2 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar2;
  iVar2 = 0;
  pcVar4 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar5 = 0;
  do {
    if ((gh_ushort)((sVar5 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999) {
      *pcVar4 = '\x01';
    }
    else {
      *pcVar4 = '\0';
    }
    sVar5 = sVar5 + 0x2000;
    iVar2 = iVar2 + 1;
    pcVar4 = pcVar4 + 1;
  } while (iVar2 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD8))) + 0x30));
  piVar6 = (*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD4)));
  if ((*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD4))) < 0x6000000) {
    piVar6 = (int *)((gh_uint)(*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD4))) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06064380))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06064380 + 0x44))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06064380 + 0x8))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06064380 + 0xA))) * -0x10000;
  iVar2 = (int)(*(volatile u16 *)((int)((u32)&scs_hnend2_06063F20 + 0xD0)));
  if (iVar2 != 0) {
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x34)) = &(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC));
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar7 = (gh_ushort *)((int)piVar6 + 0x3a);
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x3C)) = (gh_undefined2 *)((int)piVar6 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x40)) = piVar6 + 10;
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x44)) = (gh_undefined2 *)((int)piVar6 + 0x26);
    psVar10 = (short *)((int)piVar6 + 0x22);
    piVar9 = piVar6 + 9;
    piVar8 = piVar6 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar8 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar10 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar9 << 0x10;
      if ((0 < *piVar6) &&
         (((*(volatile u8 *)((int)((u32)&scs_hnend2_06064380 + 0x48))) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x34)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x44));
        psVar1 = (*(short * *)((u8 *)pipe_frame + 0x38));
        *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x40));
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x3C));
        ((s32 (*)())FN1ST(0x0600CC60))(((int)((u32)&scs_hnend2_06064380 + 0x60)));
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((int)((u32)&scs_hnend2_06063F20 + 0xD8))) + 0x30));
        iVar3 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar3) {
          if ((*puVar7 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *psVar1 + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x48)) = iVar3;
          ((s32 (*)())((int)((u32)&scs_hnend2_06060050)))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar6 + 0xb,(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x34)));
          iVar3 = (*(int *)((u8 *)pipe_frame + 0x48));
          ((s32 (*)())0x06020DDA)();
          if (7 < iVar3) {
            iVar3 = 7;
          }
          if ((((int)(short)*puVar7 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar7 & 7] != '\0')) {
            ((s32 (*)())FN1ST(0x06015740))(piVar6[iVar3]);
          }
        }
      }
      iVar2 = iVar2 + -1;
      puVar7 = puVar7 + 0x1e;
      psVar10 = psVar10 + 0x1e;
      piVar9 = piVar9 + 0xf;
      piVar8 = piVar8 + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x3C)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x3C)) + 0x1e;
      piVar6 = piVar6 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x40)) = (*(int * *)((u8 *)pipe_frame + 0x40)) + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x44)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x44)) + 0x1e;
    } while (iVar2 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* X1HNEND2 0x06060348 (S2 1 copies; x1hnend2.c f_06060348) */
LIB(X1HNEND2, 0x06060348) void sc_hnend2_06060348(void)
{
  u32 pipe_frame[20]; /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  gh_dword a0;
  sc_hnend2_060605C4();
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    ((s32 (*)())0x06043D84)();
  }
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  a0 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      ((s32 (*)())FN1ST(0x0600CC60))(((int)((u32)&scs_hnend2_06064380 + 0x60)));
      if ((psVar3[1] < (short)0x56a) && (iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000), -1 < iVar2)) {
        ((s32 (*)())((int)((u32)&scs_hnend2_06060050)))(((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        ((s32 (*)())FN1ST(0x06015740))(a0);
      }
    }
    a0 = a0 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < X006_N);
  return;
}

/* X1HNEND2 0x06060448 (S2 1 copies; x1hnend2.c f_06060448) */
LIBSYM(X1HNEND2, 0x06062F74) extern u8 scs_hnend2_06062F74[];
LIB(X1HNEND2, 0x06060448) void sc_hnend2_06060448(void)
{
  u32 pipe_frame[18]; /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  gh_dword dVar6;
  gh_dword a0;
  iVar1 = ((s32 (*)())0x06043DA8)();
  if (iVar1 != 0) {
    (*(volatile u8 *)((int)((u32)&scs_hnend2_06062F74))) = '\x01';
  }
  iVar1 = 0;
  ((s32 (*)())0x06043E8C)();
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  a0 = 0x2beee0;
  dVar6 = 0x2be7d8;
  psVar5 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar5) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar5[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar5[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar5[3] << 0x10;
      ((s32 (*)())FN1ST(0x0600CC60))(((int)((u32)&scs_hnend2_06064380 + 0x60)));
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      if ((*(volatile u8 *)((int)((u32)&scs_hnend2_06062F74))) != '\0') {
        iVar3 = (int)psVar5[3];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar4 = (int)psVar5[1];
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x1f;
        }
        iVar3 = ((s32 (*)())0x06043D90)((int)(short)(iVar4 >> 5),(int)(short)(iVar3 >> 5));
        if (iVar3 == 0) goto LAB_06060554;
        *(gh_undefined2 *)(dVar6 + 8) = *(gh_undefined2 *)(iVar3 + 8);
        *(gh_undefined2 *)(dVar6 + 4) = *(gh_undefined2 *)(iVar3 + 4);
        *(gh_undefined2 *)(dVar6 + 2) = *(gh_undefined2 *)(iVar3 + 2);
      }
      if (((psVar5[1] < (short)0x56a) && (-1 < iVar2)) && (*(short *)(dVar6 + 2) != 0xff)) {
        ((s32 (*)())((int)((u32)&scs_hnend2_06060050)))(&(*(int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        ((s32 (*)())FN1ST(0x06015740))(a0);
      }
    }
LAB_06060554:
    a0 = a0 + 0x14;
    dVar6 = dVar6 + 0xc;
    iVar1 = iVar1 + 1;
    psVar5 = psVar5 + 4;
    if (0x95 < iVar1) {
      if ('\0' < (*(volatile u8 *)((int)((u32)&scs_hnend2_06062F74)))) {
        (*(volatile u8 *)((int)((u32)&scs_hnend2_06062F74))) = (*(volatile u8 *)((int)((u32)&scs_hnend2_06062F74))) + -1;
      }
      return;
    }
  } while( 1 );
}

/* X1HNEND2 0x060605C4 (S2 3 copies; x1hnend2.c f_060605C4) */
LIBSYM(X1HNEND2, 0x06062F76) extern u8 scs_hnend2_06062F76[];
LIB(X1HNEND2, 0x060605C4) void sc_hnend2_060605C4(void)
{
  int iVar1;
  int iVar2;
  ((s32 (*)())0x06043E5C)();
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile u16 *)0x06023A1C));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((int)((u32)&scs_hnend2_06062E74 + 0xFE))));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((int)((u32)&scs_hnend2_06062E74 + 0xFC))));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(0,iVar2,iVar1);
  ((s32 (*)())FN1ST(0x0600A274))(((int)((u32)&scs_hnend2_06064380 + 0x60)));
  ((s32 (*)())0x06015650)();
  (*(volatile u16 *)((int)((u32)&scs_hnend2_06062E74 + 0xFC))) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06062E74 + 0xFC))) + 0x2d8;
  (*(volatile u16 *)((int)((u32)&scs_hnend2_06062E74 + 0xFE))) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06062E74 + 0xFE))) + 0x2d8;
  (*(volatile u16 *)((int)((u32)&scs_hnend2_06062F76))) = (*(volatile u16 *)((int)((u32)&scs_hnend2_06062F76))) + 0x1b4;
  return;
}

/* X1HNKO00 0x06060C48 (called by name by one that has copies; x1hnko00.c f_06060C48) */
LIBSYM(X1HNKO00, 0x06062004) extern u8 scs_hnko00_06062004[];
LIB(X1HNKO00, 0x06060C48) int sc_hnko00_06060C48(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_ushort uVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  iVar5 = 0;
  do {
    uVar1 = iVar5 - 0x48;
    uVar3 = 0;
    if (-1 < (int)uVar1) {
      if (((int)uVar1 < 0x32) && ((uVar1 & 4) == 0)) {
        uVar1 = iVar5 - 0x50;
      }
      uVar6 = ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) - 8;
      if (0x1f < (int)uVar6) {
        uVar6 = 0x1f;
      }
      if ((int)uVar6 < 0) {
        uVar6 = 0;
      }
      uVar2 = uVar1;
      if ((int)uVar1 < 0) {
        uVar2 = uVar1 + 3;
      }
      iVar4 = ((int)uVar2 >> 2) + -8;
      if (0x1f < iVar4) {
        iVar4 = 0x1f;
      }
      if (iVar4 < 0) {
        iVar4 = 0;
      }
      uVar2 = uVar1;
      if ((int)uVar1 < 0) {
        uVar2 = uVar1 + 3;
      }
      uVar1 = (((int)uVar2 >> 2) + (uVar1 & 1)) - 8;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      if ((int)uVar1 < 0) {
        uVar1 = 0;
      }
      uVar3 = (gh_ushort)((uVar6 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | (gh_ushort)iVar4 & 0x1f
              | 0x8000;
    }
    *(gh_ushort *)(iVar5 * 2 + ((int)((u32)&scs_hnko00_06062004))) = uVar3;
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x80);
  return iVar5;
}

/* X1HNKO00 0x06060D00 (S2 6 copies; x1hnko00.c f_06060D00) */
LIBSYM(X1HNKO00, 0x06062104) extern u8 scs_hnko00_06062104[];
LIBSYM(X1HNKO00, 0x06062204) extern u8 scs_hnko00_06062204[];
LIB(X1HNKO00, 0x06060D00) void sc_hnko00_06060D00(gh_undefined4 param_1,gh_uint param_2)
{
  gh_undefined2 *puVar1;
  gh_word *pwVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  if (param_2 == 0) {
    iVar4 = 0;
    iVar3 = 0;
    do {
      iVar5 = 0;
      pwVar2 = (gh_word *)(iVar4 * 4 + ((int)((u32)&scs_hnko00_06062204)));
      puVar1 = (gh_undefined2 *)(iVar4 * 4 + ((int)((u32)&scs_hnko00_06062104)));
      do {
        *puVar1 = 0;
        puVar1[1] = 0;
        *pwVar2 = 0xff;
        pwVar2[1] = 0x400;
        iVar5 = iVar5 + 1;
        pwVar2 = pwVar2 + 2;
        puVar1 = puVar1 + 2;
        iVar4 = iVar4 + 1;
      } while (iVar5 < 8);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 8);
  }
  else {
    iVar3 = s1st_rand16();
    *(gh_ushort *)(((param_2 & 7) + 0x38) * 4 + ((int)((u32)&scs_hnko00_06062104 + 0x2))) = (gh_ushort)iVar3 & 0xff;
  }
  return;
}

/* X1HNKO00 0x06060D94 (S2 3 copies; x1hnko00.c f_06060D94) */
LIBSYM(X1HNKO00, 0x06061F18) extern u8 scs_hnko00_06061F18[];
LIBSYM(X1HNKO00, 0x06062304) extern u8 scs_hnko00_06062304[];
LIB(X1HNKO00, 0x06060D94) void sc_hnko00_06060D94(void)
{
  int iVar1;
  int iVar2;
  ((s32 (*)())FN1ST(0x06015174))(0x11,((int)((u32)&scs_hnko00_06061F18)),((int)((u32)&sc_hnko00_06060D00)),3);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06061F18 + 0x58))) = ((s32 (*)())FN1ST(0x06013BEC))(0xf0);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((int)((u32)&scs_hnko00_06061F18 + 0x28)),0);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x4))) = (*(volatile u32 *)((int)((u32)&scs_hnko00_06061F18 + 0x58)));
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304))) = ((s32 (*)())FN1ST(0x06013BEC))(0xef);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0xC))) = 0x100;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x10))) = 3;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x14))) = 0;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x1C))) = (*(volatile u32 *)((int)((u32)&scs_hnko00_06061F18 + 0x58)));
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0xfd);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0xe);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x20))) = (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x20))) + 0x600;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x24))) = 0x100;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x28))) = 3;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x2C))) = 0;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x34))) = (*(volatile u32 *)((int)((u32)&scs_hnko00_06061F18 + 0x58)));
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0xfe);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x82);
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x3C))) = 0x100;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x40))) = 3;
  (*(volatile u32 *)((int)((u32)&scs_hnko00_06062304 + 0x44))) = 0;
  iVar2 = 0;
  iVar1 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar1 + ((int)((u32)&scs_hnko00_06062304)),0);
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (iVar2 < 3);
  sc_hnko00_06060C48();
  return;
}

/* X1HNSNOP 0x0605F8C8 (S2 1 copies; x1hnsnop.c f_0605F8C8) */
LIB(X1HNSNOP, 0x0605F8C8) int sc_hnsnop_0605F8C8(void)
{
  int iVar1;
  int pipe_r0;
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 4) {
    pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x245);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

/* X1LEMON 0x0605EF04 (S2 2 copies; x1lemon.c f_0605EF04) */
LIBSYM(X1LEMON, 0x0605EF2C) extern u8 scs_lemon_0605EF2C[];
LIBSYM(X1LEMON, 0x060603C8) extern u8 scs_lemon_060603C8[];
LIBSYM(X1LEMON, 0x06060FEC) extern u8 scs_lemon_06060FEC[];
LIB(X1LEMON, 0x0605EF04) gh_undefined4 sc_lemon_0605EF04(void)
{
  gh_undefined4 uVar1;
  (*(gh_code *)((u32)((int)((u32)&scs_lemon_0605EF2C))))();
  (*(gh_code *)((u32)((int)((u32)&scs_lemon_060603C8))))();
  uVar1 = (*(gh_code *)((u32)((int)((u32)&scs_lemon_06060FEC))))();
  return uVar1;
}

/* X1MAYAIN 0x0605E06C (S2 3 copies; x1mayain.c f_0605E06C) */
LIBSYM(X1MAYAIN, 0x06060178) extern u8 scs_mayain_06060178[];
LIB(X1MAYAIN, 0x0605E06C) gh_undefined4 sc_mayain_0605E06C(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_mayain_06060178)))(0x98d);
  return uVar1;
}

/* X1MAYAIN 0x0605E084 (S2 3 copies; x1mayain.c f_0605E084) */
LIB(X1MAYAIN, 0x0605E084) gh_undefined4 sc_mayain_0605E084(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_mayain_06060178)))(0x98e);
  return uVar1;
}

/* X1MAYAIN 0x0605E09C (S2 2 copies; x1mayain.c f_0605E09C) */
LIB(X1MAYAIN, 0x0605E09C) gh_undefined4 sc_mayain_0605E09C(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_mayain_06060178)))(0x98f);
  return uVar1;
}

/* X1MAYAIN 0x0605E0CC (S2 1 copies; x1mayain.c f_0605E0CC) */
LIB(X1MAYAIN, 0x0605E0CC) gh_undefined4 sc_mayain_0605E0CC(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_mayain_06060178)))(0x98a);
  return uVar1;
}

/* X1MAYAIN 0x0605E0E4 (S2 3 copies; x1mayain.c f_0605E0E4) */
LIB(X1MAYAIN, 0x0605E0E4) gh_undefined4 sc_mayain_0605E0E4(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_mayain_06060178)))(0x98b);
  return uVar1;
}

/* X1OPMOV 0x0605E078 (PD 2, S1 1 copies; x1opmov.c f_0605E078) */
LIB(X1OPMOV, 0x0605E078) gh_undefined4 sc_opmov_0605E078(gh_undefined2 *param_1,short param_2,short param_3,gh_uint param_4,gh_uint param_5,int param_6, gh_ushort param_7)
{
  short sVar1;
  gh_uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  if (param_6 < 0) {
    param_6 = param_6 + 7;
  }
  param_1[4] = (short)(param_6 >> 3);
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (gh_ushort)(((int)uVar2 >> 3) << 8) | (gh_ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2 + -1;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  sVar3 = param_3 + sVar1 + -1;
  param_1[0xb] = sVar3;
  param_1[0xc] = sVar4;
  param_1[0xd] = sVar3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return 0;
}

/* X1OPMOV 0x0605E144 (PD 1, S1 1 copies; x1opmov.c f_0605E144) */
LIBSYM(X1OPMOV, 0x0605FEA8) extern u8 scs_opmov_0605FEA8[];
LIB(X1OPMOV, 0x0605E144) void sc_opmov_0605E144(void)
{
  if ((*(volatile u32 *)((int)((u32)&scs_opmov_0605FEA8))) != 9999) {
    (*(volatile u32 *)((int)((u32)&scs_opmov_0605FEA8))) = (*(volatile u32 *)((int)((u32)&scs_opmov_0605FEA8))) + -1;
  }
  if ((*(volatile s32 *)((int)((u32)&scs_opmov_0605FEA8))) < 10) {
    ((s32 (*)())FN1ST(0x06005544))(((int)((u32)&scs_opmov_0605FEA8 + 0x8)),(*(volatile u32 *)0x06023A18) + 0xa0000);
  }
  if ((*(volatile u32 *)((int)((u32)&scs_opmov_0605FEA8))) == 0) {
    (*(volatile u32 *)((int)((u32)&scs_opmov_0605FEA8))) = 0xf;
  }
  return;
}

/* X1SAMPLE 0x0605E078 (PD 3, S1 1, S2 1 copies; x1sample.c f_0605E078) */
LIB(X1SAMPLE, 0x0605E078) int sc_sample_0605E078(void)
{
  int iVar1;
  iVar1 = s1st_load_wait();
  return iVar1;
}

/* X1SAMPLE 0x0605F328 (PD 3, S1 2, S2 1 copies; x1sample.c f_0605F328) */
LIBSYM(X1SAMPLE, 0x0606029C) extern u8 scs_sample_0606029C[];
LIB(X1SAMPLE, 0x0605F328) void sc_sample_0605F328(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  int iVar3;
  int iVar4;
  gh_ushort uVar5;
  gh_ushort *puVar6;
  gh_uint uVar7;
  gh_uint uVar8;
  gh_ushort *puVar9;
  int iVar10;
  iVar10 = 0;
  puVar9 = (gh_ushort *)((int)((u32)&scs_sample_0606029C));
  do {
    uVar8 = 0;
    puVar6 = puVar9;
    do {
      uVar7 = (int)((uVar8 - 0x20) + (gh_uint)((uVar8 - 0x20 & 0x80000000) != 0)) >> 1;
      if ((int)uVar7 < 0) {
        uVar7 = 0;
      }
      if (0x1f < (int)uVar7) {
        uVar7 = 0x1f;
      }
      uVar1 = uVar8;
      if ((int)uVar8 < 0) {
        uVar1 = uVar8 + 3;
      }
      uVar1 = ((int)uVar1 >> 2) + uVar8 + ((int)(((uVar8 & 0x80000000) != 0) + uVar8) >> 1) * -2 + 8
      ;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      uVar2 = uVar8;
      if ((int)uVar8 < 0) {
        uVar2 = uVar8 + 0x1f;
      }
      iVar3 = uVar8 + ((int)uVar2 >> 5) * -0x20;
      iVar4 = iVar3 + -0x10;
      if (iVar4 < 0) {
        iVar4 = 0x10 - iVar3;
      }
      if ((int)uVar1 <= iVar4 << 2) {
        uVar2 = uVar1;
        if ((int)uVar1 < 0) {
          uVar2 = uVar1 + 3;
        }
        iVar4 = (int)uVar2 >> 2;
      }
      uVar5 = (gh_ushort)iVar4;
      if (uVar8 == 100) {
        uVar5 = 0x1f;
      }
      if (uVar8 == 0x6e) {
        uVar5 = 0x1f;
      }
      if (uVar8 == 0x5a) {
        uVar5 = 0x1f;
      }
      if (uVar8 == 0x50) {
        uVar5 = 0x1f;
      }
      *puVar6 = (gh_ushort)((uVar1 & 0x1f) << 10) | (gh_ushort)((uVar7 & 0x1f) << 5) | uVar5 & 0x1f |
                0x8000;
      uVar8 = uVar8 + 1;
      puVar6 = puVar6 + 1;
    } while ((int)uVar8 < 0x80);
    iVar10 = iVar10 + 1;
    puVar9 = puVar9 + 0x80;
  } while (iVar10 < 1);
  return;
}

/* X1SAMPLE 0x0605F42C (PD 3, S1 2, S2 1 copies; x1sample.c f_0605F42C) */
LIBSYM(X1SAMPLE, 0x0605FFC4) extern u8 scs_sample_0605FFC4[];
LIBSYM(X1SAMPLE, 0x0606039C) extern u8 scs_sample_0606039C[];
LIBSYM(X1SAMPLE, 0x0606080C) extern u8 scs_sample_0606080C[];
LIB(X1SAMPLE, 0x0605F42C) gh_bool sc_sample_0605F42C(int param_1,int param_2,int param_3,int param_4,int param_5,gh_undefined4 param_6, gh_undefined4 param_7,int param_8)
{
  int iVar1;
  gh_undefined4 uVar2;
  gh_undefined4 *puVar3;
  int iVar4;
  gh_undefined1 *puVar5;
  int *a1;
  gh_code *pcVar6;
  int *piVar7;
  gh_bool bVar8;
  int iVar9;
  if ((*(volatile u8 *)((int)((u32)&scs_sample_0605FFC4))) == '\0') {
    (*(volatile u8 *)((int)((u32)&scs_sample_0605FFC4))) = '\x01';
    sc_sample_0605F328();
    iVar4 = 0;
    puVar3 = (gh_undefined4 *)((int)((u32)&scs_sample_0606039C + 0xA0));
    do {
      *puVar3 = 0xffffffff;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < 4);
    iVar4 = 0;
    puVar5 = (gh_undefined1 *)((int)((u32)&scs_sample_0606080C + 0x40));
    puVar3 = (gh_undefined4 *)((int)((u32)&scs_sample_0606080C));
    do {
      *puVar3 = 0xffffffff;
      *puVar5 = 0xff;
      puVar5 = puVar5 + 1;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < 0x10);
  }
  piVar7 = (int *)(param_1 * 4 + ((int)((u32)&scs_sample_0606039C + 0xA0)));
  if (*piVar7 == -1) {
    iVar4 = param_1 * 0x28;
    *(int *)(iVar4 + ((int)((u32)&scs_sample_0606039C))) = param_2;
    a1 = (int *)(iVar4 + ((int)((u32)&scs_sample_0606039C)));
    *(int *)(iVar4 + ((int)((u32)&scs_sample_0606039C + 0x20))) = param_3;
    *(int *)(iVar4 + ((int)((u32)&scs_sample_0606039C + 0x4))) = *a1;
    *(int *)(iVar4 + ((int)((u32)&scs_sample_0606039C + 0x24))) = param_4;
    *(int *)(iVar4 + ((int)((u32)&scs_sample_0606039C + 0x8))) = *a1 + param_3 * (param_4 + -1) * 4;
    *(gh_undefined4 *)(iVar4 + ((int)((u32)&scs_sample_0606039C + 0x10))) = 0;
    *(int *)(iVar4 + ((int)((u32)&scs_sample_0606039C + 0x14))) = param_3 * param_4 * 4 + param_2;
    iVar4 = ((s32 (*)())FN1ST(0x06015174))(0x11,(int)a1,((int)((u32)&sc_sample_0605F610)),1);
    *piVar7 = iVar4;
    if (iVar4 == -1) {
      return 1;
    }
  }
  iVar4 = 0;
  piVar7 = (int *)((int)((u32)&scs_sample_0606080C));
  do {
    if (*piVar7 == -1) break;
    iVar4 = iVar4 + 1;
    piVar7 = piVar7 + 1;
  } while (iVar4 < 0x10);
  bVar8 = iVar4 == 0x10;
  if (!bVar8) {
    *(char *)(iVar4 + ((int)((u32)&scs_sample_0606080C + 0x40))) = (char)param_1;
    iVar9 = iVar4 * 0x3c;
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xB0))) = *(gh_undefined4 *)(param_1 * 0x28 + ((int)((u32)&scs_sample_0606039C)));
    *(gh_dword *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xB4))) = param_8 * 0x100 + ((int)((u32)&scs_sample_0606029C));
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xB8))) = 0;
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xBC))) = 0;
    *(int *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xC0))) = param_3;
    *(int *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xC4))) = param_4;
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xC8))) = 0;
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xCC))) = 0;
    *(int *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xD0))) = param_3;
    *(int *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xD4))) = param_4;
    *(int *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xD8))) = param_5;
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xDC))) = param_6;
    pcVar6 = (gh_code *)0x6020e14;
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xE0))) = param_7;
    iVar1 = s1st___sdivsi3(0x1000,param_5);
    *(int *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xE4))) = iVar1;
    uVar2 = (*pcVar6)(0x10000,param_6);
    *(gh_undefined4 *)(iVar9 + ((int)((u32)&scs_sample_0606039C + 0xE8))) = uVar2;
    iVar1 = ((s32 (*)())FN1ST(0x06015174))(0x22,iVar9 + ((int)((u32)&scs_sample_0606039C + 0xB0)),0,1);
    *(int *)(iVar4 * 4 + ((int)((u32)&scs_sample_0606080C))) = iVar1;
    bVar8 = iVar1 == -1;
    if (!bVar8) {
      return 0;
    }
  }
  return bVar8;
}

/* X1SAMPLE 0x0605F5B4 (PD 3, S1 2, S2 1 copies; x1sample.c f_0605F5B4) */
LIB(X1SAMPLE, 0x0605F5B4) gh_bool sc_sample_0605F5B4(int param_1)
{
  gh_bool bVar1;
  int iVar2;
  iVar2 = *(int *)(param_1 * 4 + ((int)((u32)&scs_sample_0606039C + 0xA0)));
  bVar1 = iVar2 == -1;
  if (!bVar1) {
    ((s32 (*)())FN1ST(0x060152E8))(iVar2);
    iVar2 = 0;
    do {
      if (*(char *)(iVar2 + ((int)((u32)&scs_sample_0606080C + 0x40))) == param_1) {
        ((s32 (*)())FN1ST(0x060152E8))(*(int *)(iVar2 * 4 + ((int)((u32)&scs_sample_0606080C))));
      }
      iVar2 = iVar2 + 1;
      bVar1 = 0;
    } while (iVar2 < 0x10);
  }
  return bVar1;
}

/* X1SAMPLE 0x0605F610 (PD 3, S1 2, S2 1 copies; x1sample.c f_0605F610) */
LIB(X1SAMPLE, 0x0605F610) void sc_sample_0605F610(int *param_1,int param_2)
{
  gh_uint uVar1;
  int iVar2;
  int iVar3;
  gh_uint uVar4;
  int iVar5;
  int iVar6;
  gh_code *pcVar7;
  int iVar8;
  int iVar9;
  gh_bool bVar10;
  iVar8 = param_1[8];
  iVar9 = param_1[9];
  if (param_2 == 0) {
    iVar6 = 0;
    bVar10 = iVar8 * iVar9 < 1;
    if (!bVar10) {
      do {
        iVar5 = iVar6 * 4;
        iVar6 = iVar6 + 1;
        *(gh_undefined2 *)(*param_1 + iVar5) = 0;
        *(gh_undefined2 *)(iVar5 + *param_1 + 2) = 0;
      } while (iVar6 < iVar8 * iVar9);
      bVar10 = iVar8 * iVar9 < 1;
    }
    iVar6 = 0;
    if (!bVar10) {
      do {
        iVar5 = iVar6 * 4;
        *(gh_word *)(iVar5 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar5 + 2) = 200;
        if ((iVar6 < iVar8) || (iVar8 * (iVar9 + -1) <= iVar6)) {
          *(gh_word *)(param_1[5] + iVar5 + 2) = 200;
          *(gh_word *)(iVar5 + param_1[5]) = 0xf0;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 < iVar8 * iVar9);
    }
    *(gh_undefined2 *)param_1[5] = 0;
    *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
    iVar8 = iVar8 * iVar9 * 4;
    *(gh_undefined2 *)(param_1[5] + iVar8 + -4) = 0;
    *(gh_undefined2 *)(iVar8 + param_1[5] + -2) = 0x10;
  }
  else {
    if (((*(volatile u16 *)0x060214AC) & 8) == 0) {
      pcVar7 = (gh_code *)0x6020e14;
      iVar6 = s1st___sdivsi3(0x1400,iVar8 * iVar9);
      iVar5 = (*pcVar7)(param_2,iVar6);
      if (param_2 != iVar5 * iVar6) {
        return;
      }
    }
    iVar6 = 0;
    do {
      iVar6 = iVar6 + 1;
      iVar5 = s1st_rand16();
      uVar1 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar5,iVar8);
      iVar3 = s1st_rand16();
      *(gh_ushort *)(((iVar5 - iVar2 * iVar8) + (uVar1 & 1) * iVar8 * (iVar9 + -1)) * 4 + *param_1 + 2)
           = ((gh_ushort)iVar3 & 0x1f) * 0x80 - 0x7c0;
      iVar5 = s1st_rand16();
      uVar1 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar5,iVar8);
      uVar4 = s1st_rand16();
      *(short *)(*param_1 + ((iVar5 - iVar2 * iVar8) + (uVar1 & 1) * iVar8 * (iVar9 + -1)) * 4) =
           (short)((uVar4 & 0x1f) << 4);
    } while (iVar6 < 2);
  }
  return;
}

/* X1SAMPLE 0x0605F7AC (PD 3, S1 2, S2 1 copies; x1sample.c f_0605F7AC) */
LIB(X1SAMPLE, 0x0605F7AC) void sc_sample_0605F7AC(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_ushort *puVar4;
  gh_uint uVar5;
  gh_ushort *puVar6;
  int iVar7;
  iVar7 = 0;
  puVar6 = (gh_ushort *)((int)((u32)&scs_sample_0606080C + 0x50));
  do {
    uVar5 = 0;
    puVar4 = puVar6;
    do {
      uVar1 = uVar5;
      if ((int)uVar5 < 0) {
        uVar1 = uVar5 + 3;
      }
      uVar1 = ((int)uVar1 >> 2) + 3;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      uVar2 = uVar5;
      if ((int)uVar5 < 0) {
        uVar2 = uVar5 + 3;
      }
      uVar3 = ((int)uVar2 >> 2) + (uVar5 & 1) + 1;
      if (0x1f < (int)uVar3) {
        uVar3 = 0x1f;
      }
      *puVar4 = (gh_ushort)((uVar1 & 0x1f) << 10) | (gh_ushort)((uVar3 & 0x1f) << 5) |
                (gh_ushort)((int)uVar2 >> 2) & 0x1f | 0x8000;
      uVar5 = uVar5 + 1;
      puVar4 = puVar4 + 1;
    } while ((int)uVar5 < 0x80);
    iVar7 = iVar7 + 1;
    puVar6 = puVar6 + 0x80;
  } while (iVar7 < 1);
  return;
}

/* X1SAMPLE 0x0605F8C8 (PD 3, S1 2, S2 1 copies; x1sample.c f_0605F8C8) */
LIB(X1SAMPLE, 0x0605F8C8) void sc_sample_0605F8C8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  int iVar4;
  int iVar5;
  gh_code *pcVar6;
  int iVar7;
  int iVar8;
  gh_bool bVar9;
  int a1;
  iVar7 = param_1[8];
  iVar8 = param_1[9];
  if (param_2 == 0) {
    iVar5 = 0;
    bVar9 = iVar7 * iVar8 < 1;
    if (!bVar9) {
      do {
        iVar4 = iVar5 * 4;
        iVar5 = iVar5 + 1;
        *(gh_undefined2 *)(*param_1 + iVar4) = 0;
        *(gh_undefined2 *)(iVar4 + *param_1 + 2) = 0;
      } while (iVar5 < iVar7 * iVar8);
      bVar9 = iVar7 * iVar8 < 1;
    }
    iVar5 = 0;
    if (!bVar9) {
      do {
        iVar4 = iVar5 * 4;
        *(gh_word *)(iVar4 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar4 + 2) = 200;
        if ((iVar5 < iVar7) || (iVar7 * (iVar8 + -1) <= iVar5)) {
          *(gh_word *)(param_1[5] + iVar4 + 2) = 200;
          *(gh_word *)(iVar4 + param_1[5]) = 0xf0;
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < iVar7 * iVar8);
    }
    *(gh_undefined2 *)param_1[5] = 0;
    *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
    iVar7 = iVar7 * iVar8 * 4;
    *(gh_undefined2 *)(param_1[5] + iVar7 + -4) = 0;
    *(gh_undefined2 *)(iVar7 + param_1[5] + -2) = 0x10;
  }
  else {
    if (((*(volatile u16 *)0x060214AC) & 8) == 0) {
      pcVar6 = (gh_code *)0x6020e14;
      iVar5 = s1st___sdivsi3(0x1400,iVar7 * iVar8);
      iVar4 = (*pcVar6)(param_2,iVar5);
      if (param_2 != iVar4 * iVar5) {
        return;
      }
    }
    iVar5 = 0;
    do {
      iVar5 = iVar5 + 1;
      iVar4 = s1st_rand16();
      a1 = iVar7 * iVar8;
      iVar1 = s1st___sdivsi3(iVar4,a1);
      iVar2 = s1st_rand16();
      *(gh_ushort *)((iVar4 - iVar1 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar2 & 0x1f) * 0x80 - 0x7c0;
      iVar4 = s1st_rand16();
      iVar1 = s1st___sdivsi3(iVar4,a1);
      uVar3 = s1st_rand16();
      *(short *)(*param_1 + (iVar4 - iVar1 * a1) * 4) = (short)((uVar3 & 0x1f) << 4);
    } while (iVar5 < 2);
  }
  return;
}

/* X1SAMPLE 0x0605FA4C (PD 3, S2 1 copies; x1sample.c f_0605FA4C) */
LIBSYM(X1SAMPLE, 0x0605FA44) extern u8 scs_sample_0605FA44[];
LIBSYM(X1SAMPLE, 0x060600F4) extern u8 scs_sample_060600F4[];
LIBSYM(X1SAMPLE, 0x0606295C) extern u8 scs_sample_0606295C[];
LIB(X1SAMPLE, 0x0605FA4C) void sc_sample_0605FA4C(gh_undefined4 param_1,gh_uint param_2)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  iVar2 = (*(volatile u32 *)((int)((u32)&scs_sample_0605FA44)));
  uVar3 = param_2 & 0x3f;
  iVar1 = uVar3 * (*(volatile u32 *)((int)((u32)&scs_sample_0605FA44))) * 2;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4))) + iVar1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x8))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x8))) + iVar1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0xC))) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x10))) = 0;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x18))) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x18)));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x28))) = 0;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x24))) = uVar3 * 0x40;
  uVar3 = param_2 * 2 & 0x3f;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -1);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  iVar1 = uVar3 * iVar2 * 2;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x34))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x34))) + iVar1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x38))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x38))) + iVar1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x3C))) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x40))) = 3;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -1);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x48))) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x48)));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x54))) = uVar3 * 0x40;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x58))) = 3;
  uVar3 = param_2 * 5 & 0x3f;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  iVar1 = uVar3 * iVar2 * 2;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x64))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x64))) + iVar1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x68))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x68))) + iVar1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x6C))) = (0x40 - uVar3) * 0x40;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x70))) = 1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x78))) = (0x3f - uVar3) * iVar2 * 2 + (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x78)));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x84))) = uVar3 * 0x40;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x88))) = 1;
  return;
}

/* X1SAMPLE 0x0605FC38 (PD 3, S1 2, S2 1 copies; x1sample.c f_0605FC38) */
LIB(X1SAMPLE, 0x0605FC38) void sc_sample_0605FC38(void)
{
  u32 pipe_frame[50]; /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  gh_dword a1;
  int iVar4;
  int iVar5;
  gh_word *pwVar6;
  pwVar6 = ((gh_word *)((u8 *)pipe_frame + 0x0));
  iVar5 = 0;
  iVar4 = 0;
  do {
    iVar1 = (*(volatile u32 *)((int)((u32)&scs_sample_0605FA44 + 0x4)));
    iVar2 = (*(volatile u32 *)((int)((u32)&scs_sample_0605FA44)));
    iVar3 = 4;
    if (iVar5 != 4) {
      iVar3 = (*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) - iVar5;
    }
    iVar3 = s1st_vdp1_slot_alloc(iVar3,(*(volatile u32 *)((int)((u32)&scs_sample_0605FA44))),(*(volatile u32 *)((int)((u32)&scs_sample_0605FA44 + 0x4))),1,0x60b0000,0x10);
    *pwVar6 = 2;
    *(gh_undefined2 *)((int)((gh_word *)((u8 *)pipe_frame + 0x0)) + iVar4 + 2) = 0;
    *(gh_word *)((int)((gh_word *)((u8 *)pipe_frame + 0x0)) + iVar4 + 4) = 0xa8;
    *(gh_undefined2 *)((int)((gh_word *)((u8 *)pipe_frame + 0x0)) + iVar4 + 6) = 0;
    *(short *)((int)((gh_ushort *)((u8 *)pipe_frame + 0xA)) + iVar4 + -2) = (short)(iVar3 >> 3);
    *(gh_ushort *)((int)((gh_ushort *)((u8 *)pipe_frame + 0xA)) + iVar4) = (gh_ushort)((iVar2 >> 3) << 8) | (gh_ushort)iVar1;
    *(gh_word *)((int)((gh_word *)((u8 *)pipe_frame + 0x1C)) + iVar4) = 0xffff;
    iVar4 = iVar4 + 0x20;
    iVar5 = iVar5 + 1;
    pwVar6 = pwVar6 + 0x10;
  } while (iVar5 < 5);
  iVar5 = 0;
  a1 = ((int)((u32)&scs_sample_0605FFC4 + 0x7C));
  iVar4 = 0;
  do {
    ((s32 (*)())FN1ST(0x06015174))(0x11,iVar4 + ((int)((u32)&scs_sample_0605FFC4 + 0x4)),((int)((u32)&sc_sample_0605F8C8)),1);
    iVar2 = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) - iVar5);
    *(int *)(a1 + 0x30) = iVar2;
    ((s32 (*)())FN1ST(0x06015174))(0x22,a1,0,1);
    a1 = a1 + 0x3c;
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 0x28;
  } while (iVar5 < 2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  iVar4 = (*(volatile u32 *)((int)((u32)&scs_sample_0605FA44)));
  iVar5 = (*(volatile u32 *)((int)((u32)&scs_sample_0605FA44))) * 0x40;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4))) + iVar5;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x8))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x8))) + iVar5;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x10))) = 0;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0xC))) = 0x800;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  iVar4 = iVar4 * 0x3e;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x18))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x18))) + iVar4;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x24))) = 0x800;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x28))) = 0;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -1);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x34))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x34))) + iVar5;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x38))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x38))) + iVar5;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x3C))) = 0x800;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x40))) = 3;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -1);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x48))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x48))) + iVar4;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -2);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x54))) = 0x800;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x58))) = 3;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x64))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x64))) + iVar5;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x68))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x68))) + iVar5;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x6C))) = 0x800;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x70))) = 1;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))));
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x78))) = (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x78))) + iVar4;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))((*(volatile u32 *)((int)((u32)&scs_sample_060600F4))) + -3);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x84))) = 0x800;
  (*(volatile u32 *)((int)((u32)&scs_sample_0606295C + 0x88))) = 1;
  ((s32 (*)())FN1ST(0x06015174))(0x33,((int)((u32)&scs_sample_0606295C)),((int)((u32)&sc_sample_0605FA4C)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((int)((u32)&scs_sample_0606295C + 0x18)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((int)((u32)&scs_sample_0606295C + 0x30)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((int)((u32)&scs_sample_0606295C + 0x48)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((int)((u32)&scs_sample_0606295C + 0x60)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((int)((u32)&scs_sample_0606295C + 0x78)),0);
  sc_sample_0605F7AC();
  return;
}

/* X1SC3000 0x0605E06C (S2 3 copies; x1sc3000.c f_0605E06C) */
LIBSYM(X1SC3000, 0x0605FDC4) extern u8 scs_sc3000_0605FDC4[];
LIB(X1SC3000, 0x0605E06C) gh_undefined4 sc_sc3000_0605E06C(void)
{
  gh_undefined4 uVar1;
  uVar1 = ((s32 (*)())((int)((u32)&scs_sc3000_0605FDC4)))(0x98c);
  return uVar1;
}

/* X1SHOP_T 0x06061390 (S1 5, S2 3 copies; x1shop_t.c f_06061390) */
LIB(X1SHOP_T, 0x06061390) gh_undefined4 sc_shop_t_06061390(int param_1,int *param_2,int param_3,gh_ushort param_4,int param_5)
{
  int iVar1;
  gh_undefined4 uVar2;
  int iVar3;
  iVar1 = s1st_vdp1_slot_find_free();
  param_2[1] = iVar1;
  iVar1 = s1st_vdp1_slot_alloc(iVar1,param_2[5],param_2[6],2,param_3,0x40);
  param_2[2] = iVar1;
  iVar1 = x003_element_alloc();
  *param_2 = iVar1;
  if (iVar1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    *(short *)(iVar1 + 8) = (short)param_2[3];
    *(short *)(*param_2 + 10) = (short)param_2[4];
    if (param_5 == 0) {
      *(gh_dword *)(*param_2 + 0xc) = 0x10000;
    }
    else {
      *(int *)(*param_2 + 0xc) = param_5;
    }
    iVar3 = *param_2;
    *(gh_undefined2 *)(iVar3 + 0x10) = 2;
    *(gh_word *)(iVar3 + 0x14) = 0xa0;
    *(gh_ushort *)(iVar3 + 0x16) = param_4 | 0x2000;
    iVar1 = param_2[5];
    if (iVar1 < 0) {
      iVar1 = iVar1 + 7;
    }
    *(gh_ushort *)(iVar3 + 0x1a) = (gh_ushort)((iVar1 >> 3) << 8) | (gh_ushort)param_2[6];
    *(short *)(iVar3 + 0x18) = (short)(param_2[2] >> 3);
    *(gh_undefined2 *)(iVar3 + 0x2c) = 0;
    *(gh_undefined2 *)(iVar3 + 0x2e) = 0;
    ((s32 (*)())0x06036884)(param_1,*param_2,2);
    uVar2 = 0;
  }
  return uVar2;
}

/* X1SHOP_T 0x06061478 (PD 3, S1 5, S2 3 copies; x1shop_t.c f_06061478) */
LIB(X1SHOP_T, 0x06061478) gh_undefined4 sc_shop_t_06061478(int *param_1,int param_2,gh_undefined4 param_3)
{
  int iVar1;
  ((s32 (*)())FN1ST(0x060139F8))(param_1[1]);
  iVar1 = s1st_vdp1_slot_find_free();
  param_1[1] = iVar1;
  iVar1 = s1st_vdp1_slot_alloc(iVar1,param_1[5],param_1[6],2,param_2,0x40);
  param_1[2] = iVar1;
  *(short *)(*param_1 + 0x18) = (short)(iVar1 >> 3);
  *(gh_undefined4 *)(*param_1 + 0xc) = param_3;
  return 0;
}

/* X1SHOP_T 0x0606165C (S1 2, S2 1 copies; x1shop_t.c f_0606165C) */
LIBSYM(X1SHOP_T, 0x06063490) extern u8 scs_shop_t_06063490[];
LIB(X1SHOP_T, 0x0606165C) int sc_shop_t_0606165C(int param_1)
{
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  gh_bool bVar4;
  bVar1 = 0;
  iVar3 = 0;
  if (*(int *)(param_1 * 4 + ((int)((u32)&scs_shop_t_06063490 + 0x70))) != 0) {
    bVar4 = 1;
    while( 1 ) {
      if (bVar4) {
        iVar2 = *(int *)(param_1 * 0x1c + ((int)((u32)&scs_shop_t_06063490)));
        *(int *)(iVar2 + 0xc) = *(int *)(iVar2 + 0xc) + 0x1000;
      }
      if (bVar1) {
        iVar2 = *(int *)(param_1 * 0x1c + ((int)((u32)&scs_shop_t_06063490)));
        *(int *)(iVar2 + 0xc) = *(int *)(iVar2 + 0xc) + -0x1000;
      }
      iVar2 = *(int *)(*(int *)(param_1 * 0x1c + ((int)((u32)&scs_shop_t_06063490))) + 0xc);
      if ((int)0x14fff < iVar2) {
        bVar1 = 1;
      }
      if (iVar2 < (int)0xffff) {
        bVar1 = 0;
      }
      iVar2 = 0;
      if (iVar3 != 0) {
        bVar4 = param_1 == 0;
        do {
          if (!bVar4) {
            *(gh_dword *)(*(int *)(param_1 * 0x1c + ((int)((u32)&scs_shop_t_06063490))) + 0xc) = 0x10000;
          }
          iVar2 = iVar2 + 1;
          bVar4 = iVar2 == param_1;
        } while (iVar2 < 4);
      }
      iVar3 = sc_shop_t_06061768(param_1);
      if (iVar3 < 0) break;
      bVar4 = !bVar1;
      param_1 = iVar3;
    }
    if (iVar3 != -1) {
      if (iVar3 != -2) {
        return 0;
      }
      return param_1;
    }
  }
  return -1;
}

/* X1SHOP_T 0x0606172C (S1 2, S2 1 copies; x1shop_t.c f_0606172C) */
LIB(X1SHOP_T, 0x0606172C) gh_undefined4 sc_shop_t_0606172C(void)
{
  gh_dword dVar1;
  int iVar2;
  iVar2 = 0;
  s1st_wait_frames(1);
  dVar1 = ((int)((u32)&scs_shop_t_06063490));
  do {
    ((s32 (*)())FN1ST(0x060139F8))(*(int *)(dVar1 + 4));
    iVar2 = iVar2 + 1;
    dVar1 = dVar1 + 0x1c;
  } while (iVar2 < 4);
  return 0;
}

/* X1SHOP_T 0x06061768 (S2 1 copies; x1shop_t.c f_06061768) */
LIB(X1SHOP_T, 0x06061768) gh_undefined4 sc_shop_t_06061768(gh_undefined4 param_1)
{
  ((s32 (*)())FN1ST(0x06011560))();
  if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B4)) == 0) {
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B4)) == 0) {
      if ((((*(volatile u16 *)0x060214B4) & 0x1000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x70))) != 0)) {
        param_1 = 0;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x4000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x74))) != 0)) {
        param_1 = 1;
      }
      if ((((int)(short)(*(volatile u16 *)0x060214B4) & 0x8000U) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x78))) != 0)
         ) {
        param_1 = 2;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x2000) != 0) && (s1st_sound_cmd(0x201), (*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x7C))) != 0)) {
        param_1 = 3;
      }
    }
    else {
      s1st_sound_cmd(0x201);
      param_1 = 0xfffffffe;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    param_1 = 0xffffffff;
  }
  return param_1;
}

/* X1SHOP_T 0x06061858 (S1 2, S2 1 copies; x1shop_t.c f_06061858) */
LIBSYM(X1SHOP_T, 0x060631D0) extern u8 scs_shop_t_060631D0[];
LIB(X1SHOP_T, 0x06061858) void sc_shop_t_06061858(int param_1,gh_uint param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_undefined1 *puVar4;
  gh_undefined1 *puVar5;
  int iVar6;
  iVar6 = 0;
  if ((param_2 >> 0xe & 1) != 0) {
    ((s32 (*)())FN1ST(0x06012FF8))((*(volatile u32 *)0x06068024),((int)((u32)&scs_shop_t_060631D0)));
    puVar4 = (gh_undefined1 *)(param_1 + 400);
    iVar3 = 0;
    do {
      iVar2 = 0;
      do {
        puVar5 = puVar4;
        iVar1 = iVar3 + iVar2;
        iVar2 = iVar2 + 1;
        *puVar5 = *(gh_undefined1 *)(iVar1 + ((int)((u32)&scs_shop_t_060631D0 + 0x40)));
        puVar4 = puVar5 + 1;
      } while (iVar2 < 8);
      puVar4 = puVar5 + 0x11;
      iVar6 = iVar6 + 1;
      iVar3 = iVar3 + 8;
    } while (iVar6 < 8);
  }
  return;
}

/* X1SHOP_T 0x06061C20 (S2 1 copies; x1shop_t.c f_06061C20) */
LIBSYM(X1SHOP_T, 0x06062D90) extern u8 scs_shop_t_06062D90[];
/* named apart from the one before (10 Nov 2026): S2's X1SHOP_T keeps it elsewhere, not 4 bytes on */
LIBSYM(X1SHOP_T, 0x06062D94) extern u8 scs_shop_t_06062D94[];
LIB(X1SHOP_T, 0x06061C20) gh_undefined4 sc_shop_t_06061C20(void)
{
  ((s32 (*)())FN1ST(0x06011560))();
  if (((*(volatile u16 *)0x060214B4) & 0x4000) != 0) {
    s1st_sound_cmd(0x201);
    if ((*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) == '\x01') {
      x003_window_clear((*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x90))));
      x003_text_style_reset();
      x003_print_msg(0x77,(*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x90))),8,0);
    }
    if ((*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) < '\x01') {
      return 0;
    }
    (*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) = (*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) + -1;
    return 0;
  }
  if (((int)(short)(*(volatile u16 *)0x060214B4) & 0x8000U) == 0) {
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B0)) != 0) {
      s1st_sound_cmd(0x201);
      return 0xffffffff;
    }
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B0)) != 0) {
      s1st_sound_cmd(0x201);
      return 0xfffffffe;
    }
  }
  else {
    s1st_sound_cmd(0x201);
    if ((*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) == '\0') {
      x003_window_clear((*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x90))));
      x003_text_style_reset();
      x003_print_msg(0x78,(*(volatile u32 *)((int)((u32)&scs_shop_t_06063490 + 0x90))),6,0);
    }
    if ((*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) < '\x01') {
      (*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) = (*(volatile u8 *)((int)((u32)&scs_shop_t_06062D90))) + '\x01';
    }
  }
  return 0;
}

/* X1SHOP_T 0x06061D34 (S1 5, S2 1 copies; x1shop_t.c f_06061D34) */
LIB(X1SHOP_T, 0x06061D34) gh_undefined4 sc_shop_t_06061D34(int param_1,int param_2,gh_undefined4 param_3,int param_4,int param_5,gh_ushort param_6, gh_undefined4 param_7,gh_ushort param_8,int param_9)
{
  if (param_9 == 0) {
    *(gh_dword *)(param_2 + 0xc) = 0xffff;
  }
  else if (param_9 != -1) {
    *(int *)(param_2 + 0xc) = param_9;
  }
  *(gh_undefined2 *)(param_2 + 0x10) = 2;
  *(gh_word *)(param_2 + 0x14) = 0xa0;
  *(gh_ushort *)(param_2 + 0x16) = param_8 | 0x2000;
  if (param_5 < 0) {
    param_5 = param_5 + 7;
  }
  *(gh_ushort *)(param_2 + 0x1a) = (gh_ushort)((param_5 >> 3) << 8) | param_6;
  *(short *)(param_2 + 0x18) = (short)(param_4 >> 3);
  *(gh_undefined2 *)(param_2 + 0x2c) = 0;
  *(gh_ushort *)(param_2 + 0x2e) = *(gh_ushort *)(param_2 + 0x2e) | 0x4000;
  ((s32 (*)())0x06036884)(param_1,param_2,2);
  return 0;
}

/* X1SHOP_T 0x06061F84 (S2 2 copies; x1shop_t.c f_06061F84) */
LIB(X1SHOP_T, 0x06061F84) int sc_shop_t_06061F84(int param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  iVar1 = x002_get_unit_record(param_1);
  iVar2 = iVar1;
  iVar4 = 0;
  do {
    iVar3 = iVar4;
    if (*(short *)(iVar2 + 0x30) == param_2) break;
    iVar4 = iVar3 + 1;
    iVar2 = iVar2 + 2;
    iVar3 = -1;
  } while (iVar4 < 4);
  iVar2 = 0;
  if (iVar3 == -1) {
    do {
      if (*(short *)(iVar1 + 0x2c) == param_2) {
        return iVar2 + 4;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (iVar2 < 2);
  }
  return iVar3;
}

/* ---- tools/decomp/scene_promote.py ---- */
extern gh_undefined4 sc_btl399_0605E2A4(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
extern gh_undefined4 sc_dream_0605E480(void);
extern void sc_dream_0605E510(void);
extern void sc_dream_0605E5D0(void);
extern int sc_dream_06061AF4(gh_byte *param_1,gh_byte *param_2);

/* X1BTL399 0x0605E2A4 (S2 1 copies; x1btl399.c f_0605E2A4) */
LIB(X1BTL399, 0x0605E2A4) gh_undefined4 sc_btl399_0605E2A4(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x991;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* X1DREAM 0x0605E480 (PD 1, S1 1, S2 1 copies; x1dream.c f_0605E480) */
LIB(X1DREAM, 0x0605E480) gh_undefined4 sc_dream_0605E480(void)
{
  gh_undefined4 uVar1;
  uVar1 = (*(gh_code *)0x6068090)();
  x003_windows_close_all();
  return uVar1;
}

/* X1DREAM 0x0605E510 (PD 2, S1 1, S2 1 copies; x1dream.c f_0605E510) */
LIB(X1DREAM, 0x0605E510) void sc_dream_0605E510(void)
{
  int iVar1;
  iVar1 = x022_actor_get(0x3f);
  *(gh_dword *)(iVar1 + 0xc) = 0xffc00000;
  *(gh_dword *)(iVar1 + 0x10) = 0xffd00000;
  *(gh_undefined4 *)(iVar1 + 0x14) = 0;
  *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
  *(gh_undefined1 *)(iVar1 + 0x5d) = 4;
  iVar1 = x022_actor_get(0x40);
  *(gh_dword *)(iVar1 + 0xc) = 0xffc00000;
  *(gh_dword *)(iVar1 + 0x10) = 0xffd00000;
  *(gh_undefined4 *)(iVar1 + 0x14) = 0;
  *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
  *(gh_undefined1 *)(iVar1 + 0x5d) = 4;
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  iVar1 = x022_actor_get(0x41);
  *(gh_dword *)(iVar1 + 0xc) = 0xffc00000;
  *(gh_dword *)(iVar1 + 0x10) = 0xe5000000;
  *(gh_undefined4 *)(iVar1 + 0x14) = 0;
  *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x022_actor_get(0x42);
  *(gh_dword *)(iVar1 + 0xc) = 0xffc00000;
  *(gh_dword *)(iVar1 + 0x10) = 0xe5000000;
  *(gh_undefined4 *)(iVar1 + 0x14) = 0;
  *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
  *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
  return;
}

/* X1DREAM 0x0605E5D0 (PD 1 copies; x1dream.c f_0605E5D0) */
LIB(X1DREAM, 0x0605E5D0) void sc_dream_0605E5D0(void)
{
  int iVar1;
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x022_say(0x3d,0x80);
  iVar1 = sc_dream_0605E480();
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x022_say(0x3d,0x80);
    x022_say(0x3d,0x80);
    (*(gh_code *)0x6088000)(1);
    (*(gh_code *)0x6088000)(2);
    (*(gh_code *)0x6088000)(3);
    (*(gh_code *)0x6088000)(4);
    (*(gh_code *)0x6088000)(5);
    (*(gh_code *)0x6088000)(6);
    (*(gh_code *)0x6088000)(8);
    (*(gh_code *)0x6088000)(9);
    (*(gh_code *)0x6088000)(10);
    (*(gh_code *)0x6088000)(0xb);
    (*(gh_code *)0x6088000)(0xc);
    (*(gh_code *)0x6088000)(0xd);
    (*(gh_code *)0x6088000)(0xe);
    (*(gh_code *)0x6088000)(0xf);
    (*(gh_code *)0x6088000)(0x10);
    (*(gh_code *)0x6088000)(0x11);
    (*(gh_code *)0x6088000)(0x12);
    (*(gh_code *)0x6088000)(0x13);
    x022_say(0x3d,0x80);
    (*(gh_code *)0x6088000)(0x15);
    (*(gh_code *)0x6088000)(0x16);
    (*(gh_code *)0x6088000)(0x17);
    (*(gh_code *)0x6088000)(0x18);
    (*(gh_code *)0x6088000)(0x19);
    (*(gh_code *)0x6088000)(0x1a);
    (*(gh_code *)0x6088000)(0x1b);
    (*(gh_code *)0x6088000)(0x1c);
    (*(gh_code *)0x6088000)(0x1d);
    (*(gh_code *)0x6088000)(0x1e);
    (*(gh_code *)0x6088000)(0x21);
    (*(gh_code *)0x6088000)(0x22);
    (*(gh_code *)0x6088000)(0x23);
    (*(gh_code *)0x6088000)(0x24);
    (*(gh_code *)0x6088000)(0x25);
    (*(gh_code *)0x6088000)(0x26);
    (*(gh_code *)0x6088000)(0x27);
    x022_say(0x3d,0x80);
    (*(gh_code *)0x6088000)(0x1f);
    (*(gh_code *)0x6088000)(0x20);
    (*(gh_code *)0x6088000)(0x28);
    (*(gh_code *)0x6088000)(0x2a);
    (*(gh_code *)0x6088000)(0x2b);
    (*(gh_code *)0x6088000)(0x2c);
    (*(gh_code *)0x6088000)(0x2d);
    (*(gh_code *)0x6088000)(0x2e);
    (*(gh_code *)0x6088000)(0x2f);
    (*(gh_code *)0x6088000)(0x30);
    (*(gh_code *)0x6088000)(0x31);
    (*(gh_code *)0x6088000)(0x32);
    (*(gh_code *)0x6088000)(0x33);
    (*(gh_code *)0x6088000)(0x34);
    (*(gh_code *)0x6088000)(0x36);
    (*(gh_code *)0x6088000)(0x35);
    (*(gh_code *)0x6088000)(0x38);
    (*(gh_code *)0x6088000)(0x37);
    (*(gh_code *)0x6088000)(0x39);
  }
  x022_say(0x3d,0x80);
  return;
}

/* X1DREAM 0x06061AF4 (PD 2, S1 1, S2 1 copies; x1dream.c f_06061AF4) */
LIB(X1DREAM, 0x06061AF4) int sc_dream_06061AF4(gh_byte *param_1,gh_byte *param_2)
{
  gh_byte bVar1;
  gh_byte bVar2;
  do {
    bVar1 = *param_1;
    param_1 = param_1 + 1;
    bVar2 = *param_2;
    param_2 = param_2 + 1;
    if (bVar1 != bVar2) break;
  } while (bVar1 != 0);
  return (gh_uint)bVar1 - (gh_uint)bVar2;
}

/* ---- tools/decomp/scene_promote.py ---- */
extern void sc_btl329_06061F70(void);
extern void sc_btl329_060624D0(void);
extern void sc_btl329_06062584(void);
extern void sc_btl329_060627E8(void);
extern void sc_btl329_06062910(void);
extern void sc_btl329_06062A3C(void);
extern int sc_shop_t_060618C0(gh_undefined4 param_1,int param_2);

/* X1BTL329 0x06061F70 (S2 1 copies; x1btl329.c f_06061F70) */
LIBSYM(X1BTL329, 0x06065554) extern u8 scs_btl329_06065554[];
LIB(X1BTL329, 0x06061F70) void sc_btl329_06061F70(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_uint uVar5;
  gh_uint uVar6;
  int iVar7;
  gh_undefined2 uVar4;
  iVar7 = 0;
  uVar5 = 0xffffff10;
  uVar6 = 0xffffff40;
  do {
    uVar1 = (int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1;
    uVar3 = 0;
    if (0x60 < iVar7) {
      uVar3 = iVar7 - 0x60;
    }
    uVar2 = uVar6;
    if ((int)uVar6 < 0) {
      uVar2 = 0;
    }
    if (0x1f < (int)uVar2) {
      uVar2 = 0x1f;
    }
    if (0x1f < (int)uVar1) {
      uVar1 = 0x1f;
    }
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    uVar3 = (uVar3 & 0x1f) << 10 | (uVar2 & 0x1f) << 5 | uVar1 & 0x1f | 0x8000;
    uVar4 = (gh_undefined2)uVar3;
    if (uVar3 == 0x8000) {
      uVar4 = 0;
    }
    *(gh_undefined2 *)(iVar7 * 2 + ((int)((u32)&scs_btl329_06065554))) = uVar4;
    uVar5 = uVar5 + 3;
    iVar7 = iVar7 + 1;
    uVar6 = uVar6 + 2;
  } while (iVar7 < 0x80);
  return;
}

/* X1BTL329 0x060624D0 (S2 1 copies; x1btl329.c f_060624D0) */
LIBSYM(X1BTL329, 0x060665A2) extern u8 scs_btl329_060665A2[];
/* the variables near it, each named (10 Nov 2026): S2's X1BTL237 keeps them at other distances from one another
 * (its 0x060665A0 counter, the four sprite slots at +0xE and +0x2E and the one at +0x42 apart), so one name with
 * offsets left three of its copies original */
LIBSYM(X1BTL329, 0x060665A0) extern u8 scs_btl329_060665A0[];
LIBSYM(X1BTL329, 0x060665B0) extern u8 scs_btl329_060665B0[];
LIBSYM(X1BTL329, 0x060665D0) extern u8 scs_btl329_060665D0[];
LIBSYM(X1BTL329, 0x060665E4) extern u8 scs_btl329_060665E4[];
LIB(X1BTL329, 0x060624D0) void sc_btl329_060624D0(void)
{
  gh_dword a4;
  if ((*(volatile s8 *)((int)((u32)&scs_btl329_060665A2))) != '\0') {
    a4 = 0x2a5100;
  }
  else {
    a4 = 0x2a6300;
  }
  (*(volatile s8 *)((int)((u32)&scs_btl329_060665A2))) = (*(volatile s8 *)((int)((u32)&scs_btl329_060665A2))) == '\0';
  s1st_vdp1_slot_alloc((*(volatile u32 *)((int)((u32)&scs_btl329_060665E4))),0x30,0x30,1,a4,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)((int)((u32)&scs_btl329_060665B0))),0x20,0x20,1,0x2a1100,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)((int)((u32)&scs_btl329_060665B0 + 0x4))),0x20,0x20,1,0x2a1900,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)((int)((u32)&scs_btl329_060665B0 + 0x8))),0x20,0x20,1,0x2a2100,0);
  s1st_vdp1_slot_alloc((*(volatile u32 *)((int)((u32)&scs_btl329_060665B0 + 0xC))),0x20,0x20,1,0x2a2900,0);
  return;
}

/* X1BTL329 0x06062584 (S2 1 copies; x1btl329.c f_06062584) */
LIBSYM(X1BTL329, 0x060625E0) extern u8 scs_btl329_060625E0[];
LIBSYM(X1BTL329, 0x06065418) extern u8 scs_btl329_06065418[];
LIBSYM(X1BTL329, 0x06065E9C) extern u8 scs_btl329_06065E9C[];
LIB(X1BTL329, 0x06062584) void sc_btl329_06062584(void)
{
  short sVar1;
  int iVar2;
  sVar1 = 0;
  iVar2 = 0;
  do {
    *(int *)(iVar2 + ((int)((u32)&scs_btl329_06065E9C))) = *(int *)(iVar2 + ((int)((u32)&scs_btl329_06065418))) << 0x10;
    *(int *)(iVar2 + ((int)((u32)&scs_btl329_06065E9C + 0x4))) = *(int *)((int)&(*(volatile u32 *)((int)((u32)&scs_btl329_06065418 + 0x4))) + iVar2) << 0x10;
    *(int *)(iVar2 + ((int)((u32)&scs_btl329_06065E9C + 0x8))) = *(int *)((int)&(*(volatile u32 *)((int)((u32)&scs_btl329_06065418 + 0x8))) + iVar2) << 0x10;
    sVar1 = sVar1 + 1;
    iVar2 = sVar1 * 0xc;
  } while (sVar1 < 0xb);
  s1st_task_add(((int)((u32)&scs_btl329_060625E0)),0x100);
  return;
}

/* X1BTL329 0x060627E8 (S2 1 copies; x1btl329.c f_060627E8) */
LIBSYM(X1BTL329, 0x060653D4) extern u8 scs_btl329_060653D4[];
LIBSYM(X1BTL329, 0x06066580) extern u8 scs_btl329_06066580[];
LIB(X1BTL329, 0x060627E8) void sc_btl329_060627E8(void)
{
  int iVar1;
  int iVar2;
  iVar2 = 0;
  do {
    iVar1 = 0;
    do {
      *(gh_undefined2 *)(iVar1 * 2 + iVar2 * 8 + ((unsigned)((u32)&scs_btl329_06066580))) = 0;
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 4);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 4);
  (*(volatile u16 *)((int)((u32)&scs_btl329_060665A0))) = 0x10;
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0))) = s1st_vdp1_slot_alloc(iVar2,8,8,2,((int)((u32)&scs_btl329_06066580)),0);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0x4))) = s1st_vdp1_slot_alloc(iVar2,8,8,2,((int)((u32)&scs_btl329_06066580 + 0x8)),0);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0x8))) = s1st_vdp1_slot_alloc(iVar2,8,8,2,((int)((u32)&scs_btl329_06066580 + 0x10)),0);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0xC))) = s1st_vdp1_slot_alloc(iVar2,8,8,2,((int)((u32)&scs_btl329_06066580 + 0x18)),0);
  (*(volatile u16 *)((int)((u32)&scs_btl329_060653D4 + 0x8))) = (gh_undefined2)((*(volatile u32 *)((int)((u32)&scs_btl329_060665D0))) >> 3);
  (*(volatile u16 *)((int)((u32)&scs_btl329_060653D4 + 0x14))) = (gh_undefined2)((*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0x4))) >> 3);
  (*(volatile u16 *)((int)((u32)&scs_btl329_060653D4 + 0x20))) = (gh_undefined2)((*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0x8))) >> 3);
  (*(volatile u16 *)((int)((u32)&scs_btl329_060653D4 + 0x2C))) = (gh_undefined2)((*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0xC))) >> 3);
  s1st_task_add(((int)((u32)&sc_btl329_06062910)),0x100);
  s1st_task_add(((int)((u32)&sc_btl329_06062A3C)),0x100);
  return;
}

/* X1BTL329 0x06062910 (S2 1 copies; x1btl329.c f_06062910) */
LIB(X1BTL329, 0x06062910) void sc_btl329_06062910(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  (*(volatile s16 *)((int)((u32)&scs_btl329_060665A0))) = (*(volatile s16 *)((int)((u32)&scs_btl329_060665A0))) + -1;
  iVar4 = (int)(*(volatile s16 *)((int)((u32)&scs_btl329_060665A0)));
  iVar2 = iVar4 + 4;
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar4 + 0x13;
  }
  iVar3 = *(int *)((iVar2 + (iVar1 >> 4) * -0x10) * 4 + ((int)((u32)&scs_btl329_06065418 + 0x84)));
  iVar2 = iVar4 + 2;
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar4 + 0x11;
  }
  iVar2 = *(int *)((iVar2 + (iVar1 >> 4) * -0x10) * 4 + ((int)((u32)&scs_btl329_06065418 + 0x84)));
  iVar1 = iVar4;
  if (iVar4 < 0) {
    iVar1 = iVar4 + 0xf;
  }
  iVar1 = *(int *)((short)((*(volatile s16 *)((int)((u32)&scs_btl329_060665A0))) + (short)(iVar1 >> 4) * -0x10) * 4 + ((int)((u32)&scs_btl329_06065418 + 0x84)));
  if (iVar4 < 1) {
    (*(volatile s16 *)((int)((u32)&scs_btl329_060665A0))) = 0x10;
  }
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580))) = (gh_ushort)(iVar3 << 10) | (gh_ushort)(iVar3 << 5) | 0x8000 | (gh_ushort)iVar3;
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2))) = (gh_ushort)(iVar2 << 10) | (gh_ushort)(iVar2 << 5) | 0x8000 | (gh_ushort)iVar2;
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x4))) = (gh_ushort)(iVar1 << 10) | (gh_ushort)(iVar1 << 5) | 0x8000 | (gh_ushort)iVar1;
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x6))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x8))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0xA))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0xC))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0xE))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x4)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x10))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x12))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x4)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x14))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x16))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x18))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x4)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x1A))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x1C))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580)));
  (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x1E))) = (*(volatile u16 *)((int)((u32)&scs_btl329_06066580 + 0x2)));
  return;
}

/* X1BTL329 0x06062A3C (S2 1 copies; x1btl329.c f_06062A3C) */
LIB(X1BTL329, 0x06062A3C) void sc_btl329_06062A3C(void)
{
  gh_undefined2 uVar1;
  gh_undefined2 *puVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_undefined2 *local_10;
  gh_undefined2 *puStack_c;
  gh_undefined2 *puStack_8;
  gh_undefined2 *puStack_4;
  iVar3 = 0;
  local_10 = (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0)));
  puStack_c = (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0x4)));
  puVar2 = (gh_undefined2 *)((int)((u32)&scs_btl329_06066580));
  puStack_8 = (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0x8)));
  puStack_4 = (*(volatile u32 *)((int)((u32)&scs_btl329_060665D0 + 0xC)));
  puVar4 = (gh_undefined2 *)&(*(volatile s16 *)((int)((u32)&scs_btl329_06066580 + 0x18)));
  do {
    uVar1 = *puVar2;
    puVar2 = puVar2 + 1;
    *local_10 = uVar1;
    *puStack_c = *(gh_undefined2 *)(((u8 *)((int)((u32)&scs_btl329_06066580 + 0x8))) + iVar3 * 2);
    *puStack_8 = *(gh_undefined2 *)(((u8 *)((int)((u32)&scs_btl329_06066580 + 0x10))) + iVar3 * 2);
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    *puStack_4 = uVar1;
    local_10 = local_10 + 1;
    puStack_c = puStack_c + 1;
    iVar3 = iVar3 + 1;
    puStack_8 = puStack_8 + 1;
    puStack_4 = puStack_4 + 1;
  } while (iVar3 < 4);
  return;
}

/* X1SHOP_T 0x060618C0 (S2 1 copies; x1shop_t.c f_060618C0) */
LIB(X1SHOP_T, 0x060618C0) int sc_shop_t_060618C0(gh_undefined4 param_1,int param_2)
{
  u8 *p90 = (u8 *)((int)((u32)&scs_shop_t_06062D90));
  u8 *p91 = (u8 *)((int)((u32)&scs_shop_t_06062D90 + 0x1));
  int *g = (int *)((int)((u32)&scs_shop_t_06063490 + 0x80));
  gh_bool bVar1;
  gh_bool bVar2;
  int iVar3;
  int iVar4;
  char cVar5;
  char cVar7;
  gh_dword dVar6;
  int *piVar8;
  int iVar9;
  gh_uint a4;
  gh_bool bVar10;
  cVar7 = '\0';
  *p90 = '\0';
  *p91 = '\0';
  bVar1 = 0;
  bVar2 = 0;
  g[0] = x003_element_alloc();
  if ((g[0] == 0) || (g[1] = x003_element_alloc(), g[1] == 0)) {
    iVar3 = -1;
  }
  else {
    *(gh_undefined2 *)(g[0] + 8) = 0x10;
    *(gh_undefined2 *)(g[0] + 10) = 0xc;
    *(gh_undefined2 *)(g[1] + 8) = 0x10;
    *(gh_undefined2 *)(g[1] + 10) = 0xc;
    iVar3 = 0;
    ((s32 (*)())FN1ST(0x06012FF8))(((int)((u32)&scs_shop_t_06062D94)),0x60be000);
    do {
      iVar9 = 0;
      do {
        iVar4 = s1st_vdp1_slot_find_free();
        *(int *)(iVar3 * 8 + ((unsigned)((u32)&scs_shop_t_06063490 + 0xB0)) + iVar9 * 4) = iVar4;
        iVar4 = s1st_vdp1_slot_alloc
                          (iVar4,0x20,0x18,2,iVar3 * 0x600 + iVar9 * 0x300 + 0x60be000,0x40);
        *(int *)(iVar3 * 8 + ((unsigned)((u32)&scs_shop_t_06063490 + 0xA0)) + iVar9 * 4) = iVar4;
        iVar9 = (int)(char)((char)iVar9 + '\x01');
      } while (1 >= iVar9);
      iVar3 = (int)(char)((char)iVar3 + '\x01');
      a4 = (gh_uint)(1 < iVar9);
    } while ((int)a4 >= iVar3);
    g[2] = x003_window_open_se(0x6b,param_2,0x20,0x18,(gh_uint)((int)a4 < iVar3));
    g[3] = x003_window_open_se(0xd6,param_2,0x20,0x18,a4);
    iVar9 = x003_window_open_se(0xa0,param_2,0x30,0x10,0);
    iVar3 = g[2];
    g[4] = iVar9;
    *(gh_undefined2 *)(g[2] + 0x16) = 3;
    *(gh_undefined2 *)(g[3] + 0x16) = 4;
    *(gh_undefined2 *)(iVar9 + 0x16) = 5;
    sc_shop_t_06061D34(iVar3,g[0],g[12],g[8],0x20,0x18,0x60be000,0,0x10000);
    sc_shop_t_06061D34(g[3],g[1],g[14],g[10],0x20,0x18,0x60be600,0,0x10000
              );
    x003_window_clear(g[4]);
    x003_text_style_reset();
    x003_print_msg(0x77,g[4],8,0);
    do {
      cVar7 = cVar7 + '\x01';
      if ('\x06' < cVar7) {
        if (*p90 == '\0') {
          bVar10 = !bVar1;
          dVar6 = ((int)((u32)&scs_shop_t_06063490 + 0xA0));
          iVar3 = g[0];
          bVar1 = bVar10;
LAB_06061afa:
          *(short *)(iVar3 + 0x18) = (short)(*(int *)(dVar6 + (gh_uint)bVar10 * 4) >> 3);
        }
        else if (*p90 == '\x01') {
          bVar10 = !bVar2;
          dVar6 = ((int)((u32)&scs_shop_t_06063490 + 0xA8));
          iVar3 = g[1];
          bVar2 = bVar10;
          goto LAB_06061afa;
        }
        cVar7 = '\0';
      }
      if (*p91 == '\0') {
        iVar3 = g[*p90];
        *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + 0x1000;
      }
      if (*p91 == '\x01') {
        iVar3 = g[*p90];
        *(int *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + -0x1000;
      }
      iVar3 = (int)*p90;
      piVar8 = &g[iVar3];
      if ((int)0x14fff < *(int *)(*piVar8 + 0xc)) {
        *p91 = '\x01';
      }
      if (*(int *)(*piVar8 + 0xc) < (int)0xffff) {
        *p91 = '\0';
      }
      iVar9 = g[1];
      if ((iVar3 == 0) || (iVar9 = g[0], iVar3 == 1)) {
        *(gh_dword *)(iVar9 + 0xc) = 0x10000;
      }
      s1st_wait_frames(1);
      cVar5 = sc_shop_t_06061C20();
    } while (-1 < cVar5);
    x003_window_close_se(g[2]);
    x003_window_close_se(g[3]);
    x003_window_close_se(g[4]);
    s1st_wait_frames(1);
    ((s32 (*)())FN1ST(0x060139F8))(g[12]);
    ((s32 (*)())FN1ST(0x060139F8))(g[13]);
    ((s32 (*)())FN1ST(0x060139F8))(g[14]);
    ((s32 (*)())FN1ST(0x060139F8))(g[15]);
    if (cVar5 == -1) {
      iVar3 = (int)*p90;
    }
    else {
      iVar3 = 0;
      if (cVar5 == -2) {
        iVar3 = 1;
      }
    }
  }
  return iVar3;
}

/* by hand, 10 Nov 2026: S3 own functions with copies on S2 that scene_promote.py doesn't make (a LIBSYM already at the
 * address, or a new one it reckons too near another) */

/* X1BTL301 0x0605E3DC (S2 2 copies; x1btl301.c btl301_wait_flag_task, under the name lib_battle1.c's LIBSYM gives
 * it): a task: once flag 0x114 is set, the scene's far units set up (0x0605E368 in X1BTL301) and the task removed
 * (r0 the removal's, else the flag test's) */
LIBSYM(X1BTL301, 0x0605E368) extern void scs_btl301_0605E368(void);
LIB(X1BTL301, 0x0605E3DC) s32 sc_wait_flag_task(void)
{
    s32 r = x002_flag_test(0x114);

    if (r == 1) {
        scs_btl301_0605E368();
        r = s1st_task_remove(sc_wait_flag_task);
    }
    return r;
}

/* X1BTL319 0x0605E5E4 (S2 1 copy; x1btl319.c hdr_16): header slot 16, the floor and gate set up (0x0605EEAC in
 * X1BTL319), then the region map's marks (0x0605E670) */
LIBSYM(X1BTL319, 0x0605E670) extern void scs_btl319_0605E670(void);
LIBSYM(X1BTL319, 0x0605EEAC) extern void scs_btl319_0605EEAC(void);
LIB(X1BTL319, 0x0605E5E4) s32 sc_btl319_0605E5E4(void)
{
    scs_btl319_0605EEAC();
    scs_btl319_0605E670();
    return 0;
}

#pragma GCC diagnostic pop   /* scene_promote.py adds its blocks above this line */
