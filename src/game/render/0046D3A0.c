/* cflags:  */

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
void moby_clear_scratch_table(void);
int moby_draw_begin(void);
void moby_draw_finish(void);
int func_00470BF0(unsigned int arg0, unsigned int arg1, int arg2, int arg3);
int func_004E7450(unsigned int arg0);
extern char D_00117A60[];
extern int moby_array;
int D_00221408 = 0;
extern int D_00221438;
/* Draws all mobys of the frame. */
void func_0046D3A0()
{
  int flags; // $a3

  moby_draw_begin();
  func_004E7450((unsigned int)D_00117A60);
  moby_clear_scratch_table();
  flags = 1;
  if ( D_00221438 )
  {
    D_00221438 = 0;
    flags = 3;
  }
  D_00221408 = func_00470BF0(moby_array, D_00221408, -1, flags);
  moby_draw_finish();
}
