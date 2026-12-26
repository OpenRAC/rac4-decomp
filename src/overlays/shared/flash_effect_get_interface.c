/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char flash_effect_interface;
/* When the second argument is 0, stores 8 through the third and returns the address of
   `flash_effect_interface`; otherwise returns 0. Probably a table lookup. */
void *flash_effect_get_interface(long a1, long index, int *count_out)
{
  if (index) return 0;
  *count_out = 8;
  return &flash_effect_interface;
}
