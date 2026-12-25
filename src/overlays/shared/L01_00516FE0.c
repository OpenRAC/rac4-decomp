#include "common.h"

/* Returns 1.0 in state 1, -1.0 in state 4 and 0 otherwise. */
f32 func_L01_00516FE0(void *moby)
{
  f32 direction;
  u8 state;
  state = *((u8 *) (((s8 *) moby) + 0x20));
  if (state != 1)
  {
    direction = 0.0f;
    if (state == 4)
    {
      return -1.0f;
    }
    {
      f32 rac4_value_0 = direction;
      return rac4_value_0;
    }
  }
  direction = 1.0f;
  return direction;
}
