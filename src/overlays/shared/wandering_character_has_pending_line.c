/* cflags: -G8 -fschedule-insns -fschedule-insns2 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef s32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
int func_0056FBC0(int arg0);
extern u8 wandering_character_line_table[];
/* Returns 1 when func_0056FBC0 is true for any of the three entries (other than -1) in the row
   of `wandering_character_line_table` picked by pvar 0x380, else 0. */
int wandering_character_has_pending_line(int moby)
{
  int slot; // $s0
  int pvars; // $s1
  int i; // $v0
  int *entry;
  int off;
  int *base = (int *)wandering_character_line_table;
  bool found; // dc
  int result; // $v0

  slot = (s32)(0);
  pvars = *(_DWORD *)(moby + 172);
  for (;;)
  {
    off = slot * 4;
    i = *(_DWORD *)(pvars + 896);
    entry = (int *)((off + i * 24) + (unsigned int)base);
    if (*entry == -1)
    {
      slot = (int)slot + 1;
    }
    else
    {
      found = func_0056FBC0(*(__int16 *)entry) != 0;
      result = 1;
      if ( found )
        return result;
      slot = (int)slot + 1;
    }
    if ( slot >= 3 )
      break;
  }
  return 0;
}
