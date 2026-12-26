/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"
extern char class_26a9_interface;
/* Returns `class_26a9_interface` and writes its size, 8, to size when index is 0; returns 0 otherwise. */
void *class_26a9_get_interface_l02(long a1, long index, int *size)
{
  if (index) return 0;
  *size = 8;
  return &class_26a9_interface;
}
