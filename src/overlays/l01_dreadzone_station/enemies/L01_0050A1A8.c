/* cflags: -Wuninitialized */
#include "common.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
void func_L01_0050A208(void *);
void func_00591BD8(void * arg0, int arg1, int arg2);
void func_L01_005A8A28(void * arg0);
void func_L01_005BAE58(void * arg0, void * arg1, void * arg2, float arg3, float arg4);
/* Removes the station boss: calls func_L01_0050A208, spawns an effect at its position, enables
   its unit and moves it to state 1. */
void func_L01_0050A1A8(void *moby)
{




  func_L01_0050A208(moby);
  func_L01_005BAE58(moby, (char *)moby + 16, (void *)0x8000, 1.0f, 4.0f);
  func_L01_005A8A28(moby);
  func_00591BD8(moby, 1, 0);
  return;
}
