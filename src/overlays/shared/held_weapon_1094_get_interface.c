/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char held_weapon_1094_interface;
/* When the second argument is zero, writes 8 to the output and returns the address of a small
   table; otherwise returns null. */
void *held_weapon_1094_get_interface(long a1, long a2, int *a3)
{
  if (a2) return 0;
  *a3 = 8;
  return &held_weapon_1094_interface;
}
