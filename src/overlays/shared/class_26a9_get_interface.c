/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char class_26a9_interface;
/* When the second argument is zero, writes 8 to the size output and returns the address of
   `class_26a9_interface`; otherwise returns 0. */
void *class_26a9_get_interface(long a1, long a2, int *size_out)
{
  if (a2) return 0;
  *size_out = 8;
  return &class_26a9_interface;
}
