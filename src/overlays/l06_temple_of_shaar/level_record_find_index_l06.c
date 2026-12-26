/* cflags:  -Wuninitialized */
#include "common.h"
#include "names/levels.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
extern u32 D_00222700;
/* Searches the 32-byte entries listed by the block at D_00222700 for one of type 1 whose word at
   +0xC equals key, and returns its index, or 0xFFFF if there is none. */
int level_record_find_index_l06(int key)
{
  int index; // $a1
  int count; // $a2
  unsigned int entry; // $v1

  index = (s32)(0);
  if ( D_00222700 )
  {
    count = *(int *)(D_00222700 + 12308);
    entry = *(_DWORD *)(D_00222700 + 12312);
    if ( count > 0 )
    {
      do
      {
        if ( *(_WORD *)entry == 1 )
        {
          if ( *(_DWORD *)(entry + 12) == key )
            return (unsigned __int16)index;
          index = (int)index + 1;
        }
        else
        {
          index = (int)index + 1;
        }
        entry += 32;
      }
      while ( index < count );
    }
  }
  return 0xFFFF;
}
