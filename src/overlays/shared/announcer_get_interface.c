/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char announcer_interface;
/* When the second argument is zero, stores 8 through the last argument and returns the address
   of a table; otherwise returns 0. The 8 is probably the table's size or entry count. */
void *announcer_get_interface(long a1, long a2, int *size_out)
{
  if (a2) return 0;
  *size_out = 8;
  return &announcer_interface;
}
