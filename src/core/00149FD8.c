/* cflags: @divpad -O2 -G8 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

void func_00149FD8(f32 *a, f32 *b, s32 i, f32 *out)
{
  f32 *p = b + (i * 2);
  f32 d = (p[0] * p[0]) + (p[1] * p[1]);
  float new_var;
  d = 1.0f / d;
  out[0] = d * ((a[0] * p[0]) - (a[1] * p[1]));
  new_var = (a[1] * p[0]) + (a[0] * p[1]);
  do
  {
    out[1] = d * new_var;
  }
  while (0);
}
