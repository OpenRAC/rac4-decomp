#include "common.h"

// Store a2 into the first empty slot of a 16-entry table after index a1.
void func_L13_004FE320(s32 a0, s32 i, s32 val, u8 *base)
{
  s32 *p;
  s32 *new_var;
  i++;
  loop:
  if (i >= 0x10)
  {
    return;
  }

  new_var = (s32 *) (base - 0x53F0);
  ;
  if ((*(new_var + i)) != 0)
  {
 do { } while (0);
    i++;
    goto loop;
  }
  *(new_var + i) = val;
}
