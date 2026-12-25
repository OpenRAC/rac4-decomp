/* cflags: @divpad -O2 -G8 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/core.h"

/* Divides the complex value a by entry i of the complex table `table` into out. */
void voice_unrotate_residual(f32 *value, f32 *table, s32 index, f32 *out)
{
  f32 *p = table + (index * 2);
  f32 inverse_norm = (p[0] * p[0]) + (p[1] * p[1]);
  float new_var;
  inverse_norm = 1.0f / inverse_norm;
  out[0] = inverse_norm * ((value[0] * p[0]) - (value[1] * p[1]));
  new_var = (value[1] * p[0]) + (value[0] * p[1]);
  do
  {
    out[1] = inverse_norm * new_var;
  }
  while (0);
}
