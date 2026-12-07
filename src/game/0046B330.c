#include "common.h"

extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern u8 D_1F87F0[];

/* Reads a per-slot byte; if below 3, shifts a looked-up word by it, else 0. */
s32 func_0046B330(s32 arg0, s32 arg1)
{
  s32 s;
  void *p;
  s = D_1F87F0[(arg1 * 0xC) + (((arg0 - 1) % 20) * 0x304) + 9];
  if (s >= 3)
  {
    return 0;
  }
  p = func_0054A998(func_0054AB08(arg0, arg1));
  return (*((s32 *) (((char *) p) + 0x1C))) >> s;
}
