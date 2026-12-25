/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
typedef long long s128; typedef unsigned long long u128;

s32 func_L00_0069E6E0(s32, f32, f32);               /* extern */
s32 func_L00_0069E7A8(s32);                         /* extern */

/* Calls an element method with the mode on the main element; when it succeeds and the mode is
   nonzero, also passes it two floats. Returns 0 on failure. */
s32 func_L00_00713390(void *line, s32 mode, f32 first, f32 second) {
  s32 temp_4;
  long snapshot_arg1 = mode;
  temp_4 = *((s32 *) (((u8 *) line) + 0x14));
  if (temp_4 != 0xFFFFFFFF)
  {
    if (func_L00_0069E7A8(temp_4) != 0)
    {
      if (snapshot_arg1 != 0)
      {
        return func_L00_0069E6E0(*((s32 *) (((u8 *) line) + 0x14)), first, second);
      }
      return 1;
    }
    return 0;
  }
  return 0;
}
