/* cflags: -Wuninitialized */
#include "common.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;

/* Returns the word at offset 0x170 of the object's pvars. */
__int64 func_L41_0046ECE8(int moby)
{
  return *(int *)(*(_DWORD *)(moby + 172) + 368);
}
