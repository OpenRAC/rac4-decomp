/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_002210D0;
/* When the second argument is zero, stores 8 in *a3 and returns the address of a fixed block;
   otherwise returns 0. */
void *func_L01_0041EA68(long a1, long a2, int *a3)
{
  if (a2) return 0;
  *a3 = 8;
  return &D_002210D0;
}
