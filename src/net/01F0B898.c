/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern void func_01F0C090(const char *, s32);
extern s32 D_0019E698[];

// Checks the three range bounds of the object and returns the table entry at index word 0x34.
s32 func_01F0B898(s32 *arg0)
{
  int new_var4;
  int new_var;
  s32 *new_var2;
  s32 **new_var3;
  if (arg0[0x33] > arg0[0x31])
  {
    do
    {
      func_01F0C090(D_0019E698, 0x223);
    }
    while (0);
  }
  if (arg0[0x34] < arg0[0x35])
  {
    func_01F0C090(D_0019E698, 0x224);
  }
  new_var2 = arg0;
  if (new_var2[0x34] >= (new_var2[0x35] + new_var2[0x32]))
  {
    func_01F0C090(D_0019E698, 0x225);
  }
  new_var = 2;
  new_var3 = &new_var2;
  new_var4 = (*new_var3)[0x34];
  new_var4 = (new_var4 << new_var) + (*new_var3)[0x30];
  return *((s32 *) new_var4);
}
