/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_00221028;
/* When the second argument is zero, stores 8 in *a3 and returns the address of a fixed block;
   otherwise returns 0. */
void *func_L01_004148F8(long a1, long a2, int *a3)
{
  if (a2) return 0;
  *a3 = 8;
  return &D_00221028;
}
