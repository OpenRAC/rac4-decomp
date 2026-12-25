/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_002219D8;
/* When the second argument is zero, writes 8 to the size output and returns the address of
   D_002219D8; otherwise returns 0. */
void *func_L01_00478920(long a1, long a2, int *size_out)
{
  if (a2) return 0;
  *size_out = 8;
  return &D_002219D8;
}
