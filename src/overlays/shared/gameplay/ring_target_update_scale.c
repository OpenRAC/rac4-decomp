/* cflags:  -Wuninitialized -Wa,-G0 */
#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
extern u8 ring_target_ring_settings[];
/* Sets the target's scale from the class scale and the table entry of its top ring, times 0.66. */
void ring_target_update_scale(int moby)
{
  int vars; // $a2
  __int64 result; // $v0

  vars = *(_DWORD *)(moby + 172);
  result = (int)&ring_target_ring_settings + 12 * *(__int16 *)(vars + 248);
  *(float *)(moby + 112) = (float)(*(float *)(*(_DWORD *)(moby + 36) + 36)
                               * *((float *)&ring_target_ring_settings + 3 * *(__int16 *)(vars + 248)))
                       * 0.66000003f;
  return;
}
