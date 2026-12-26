/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char rocket_launcher_interface;
/* When the second argument is zero, stores 8 in *a3 and returns the address of a fixed block;
   otherwise returns 0. */
void *rocket_launcher_get_interface(long a1, long a2, int *a3)
{
  if (a2) return 0;
  *a3 = 8;
  return &rocket_launcher_interface;
}
