/* Ghidra's types and helpers, for drafts made by tools/decomp/ghidra2c.py (to be replaced by our own as a draft
 * is read and named). */
#ifndef GHIDRA_H
#define GHIDRA_H
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
typedef unsigned char undefined, undefined1, byte;
typedef unsigned short undefined2, word, ushort;
typedef unsigned int undefined4, dword, uint;
typedef unsigned long long undefined8, ulonglong;
typedef long long longlong;
typedef int bool;
typedef s32 code();
#define true 1
#define false 0
#define CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))
#endif
