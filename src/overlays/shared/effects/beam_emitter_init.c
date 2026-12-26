/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
typedef int solver_s128 __attribute__((mode(TI)));
typedef unsigned int solver_u128 __attribute__((mode(TI)));
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef solver_u128 _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
typedef char solver_guard_int32[(sizeof(int)==4)?1:-1];
typedef char solver_guard_u32[(sizeof(u32)==4)?1:-1];
typedef char solver_guard_s32[(sizeof(s32)==4)?1:-1];
typedef char solver_guard_ptr32[(sizeof(void *)==4)?1:-1];
typedef char solver_guard_quad128[(sizeof(solver_u128)==16)?1:-1];
int func_0055DE40(void *arg0);
extern char *level_cuboids;
/* Sets up a beam object from its cuboid: copies the cuboid's position into the vars and sets the
   byte at +0x30. With no cuboid it calls 0055DE40 instead. */
void beam_emitter_init(void *moby)
{
  char *cuboid;
  char *vars; // $a1

  vars = *(char **)((char *)moby + 172);
  if ( *(s32 *)(vars + 48) == -1 )
    { (void)(func_0055DE40(moby)); return; }
  *(_BYTE *)((char *)moby + 48) = -1;
  { u32 quad_offset_tmp = (u32)*(s32 *)(vars + 48) << 7; cuboid = (char *)(quad_offset_tmp + (u32)level_cuboids); }
  {
    solver_u128 position = *(solver_u128 *)((char *)cuboid + 48);
    *(solver_u128 *)((char *)vars + 32) = position;
  }
  return;
}
