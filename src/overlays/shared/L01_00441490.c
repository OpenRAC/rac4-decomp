/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_00221570;
/* When the second argument is 0, stores 8 through the third and returns the address of
   D_00221570; otherwise returns 0. Probably a table lookup. */
void *func_L01_00441490(long a1, long index, int *count_out)
{
  if (index) return 0;
  *count_out = 8;
  return &D_00221570;
}
