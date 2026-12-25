#include "common.h"
#include "names/pal/levels.h"

/* Adds the step to a phase that wraps within 0 to 2 and returns it reflected into 0 to 1. */
f32 ping_pong_advance(f32 *phase, f32 step)
{
  f32 result;
  f32 wrapped;
  f32 next;
  f32 value;
  next = (*phase) + step;
  *phase = next;
  if (next > 2.0f)
  {
    value = next - 2.0f;
    goto block_4;
  }
  if (next < 0.0f)
  {
    value = next + 2.0f;
    block_4:
    *phase = value;

  }
  wrapped = *phase;
  if (wrapped <= 1.0f)
  {
    result = wrapped;
  }
  else
  {
    result = 2.0f - wrapped;
  }
  return result;
}
