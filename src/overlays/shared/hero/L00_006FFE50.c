/* US clamped slot getter; layout from OpenRAC PAL L00_00703BE8.c at 3181de05. */
#include "common.h"

/* Returns the word at byte offset 2616 of the 0x44-byte record numbered `index`, clamped to 0 to
   31. */
s32 func_L00_006FFE50(u8 *base, s32 index)
{
  s32 *parameter_view;
  if (index >= 0x20)
  {
    index = 0x1F;
  }
  parameter_view = &index;
  if ((*parameter_view) < 0)
  {
    index = 0;
  }
  return *((s32 *) ((base + (index * 0x44)) + 2616));
}
