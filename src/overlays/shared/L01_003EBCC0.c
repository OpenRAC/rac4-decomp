/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_00220E48;
/* When the second argument is zero, writes 8 to the output and returns the address of a small
   table; otherwise returns null. */
void *func_L01_003EBCC0(long a1, long a2, int *a3)
{
  if (a2) return 0;
  *a3 = 8;
  return &D_00220E48;
}
