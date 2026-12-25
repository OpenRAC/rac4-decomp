#include "common.h"

extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern u8 D_1F87F0[];

/* Returns word +0x1C of a challenge's definition shifted right by the number of times it was
   completed, or 0 from the third time on. */
s32 func_0046B330(s32 level, s32 index)
{
  s32 completions;
  void *p;
  completions = D_1F87F0[(index * 0xC) + (((level - 1) % 20) * 0x304) + 9];
  if (completions >= 3)
  {
    return 0;
  }
  p = func_0054A998(func_0054AB08(level, index));
  return (*((s32 *) (((char *) p) + 0x1C))) >> completions;
}
