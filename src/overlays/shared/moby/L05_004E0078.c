/* cflags:  -Wuninitialized */
#include "common.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
int func_L05_004DEB20(int arg0);
/* Runs the turret's setup and clears the flag at vars+0x14E. */
int func_L05_004E0078(int moby)
{
  int result; // $v0
  int vars; // $s0

  vars = *(_DWORD *)(moby + 172);
  result = func_L05_004DEB20(moby);
  *(_WORD *)(vars + 334) = 0;
  return result;
}
