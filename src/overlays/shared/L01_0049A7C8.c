/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_00221CC8;
/* When the second argument is zero, stores 8 through the last argument and returns the address
   of a table; otherwise returns 0. The 8 is probably the table's size or entry count. */
void *func_L01_0049A7C8(long a1, long a2, int *size_out)
{
  if (a2) return 0;
  *size_out = 8;
  return &D_00221CC8;
}
