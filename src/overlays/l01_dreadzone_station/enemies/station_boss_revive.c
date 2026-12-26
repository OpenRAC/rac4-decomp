/* cflags: -Wuninitialized */
#include "common.h"
#include "names/levels.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
void station_boss_show_all_parts(void *);
void func_00591BD8(void * arg0, int arg1, int arg2);
void moby_unit_enable(void * arg0);
void moby_nav_target_init(void * arg0, void * arg1, void * arg2, float arg3, float arg4);
/* Revives the station boss: calls `station_boss_show_all_parts`, sets its navigation target to its own
   position, enables its unit and moves it to state 1. */
void station_boss_revive(void *moby)
{




  station_boss_show_all_parts(moby);
  moby_nav_target_init(moby, (char *)moby + 16, (void *)0x8000, 1.0f, 4.0f);
  moby_unit_enable(moby);
  func_00591BD8(moby, 1, 0);
  return;
}
