/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

void *func_00588670(s32, s32, s32);                 /* extern */

/* Gets the handler table of the moby class (id at offset 0xBC) and returns 1 when there is none
   or its second method returns nonzero, else 0. */
s32 moby_switch_is_satisfied(void *moby) {
  s32 result;
  void *handlers;
  handlers = func_00588670(*((s16 *) (((u8 *) moby) + 0xBC)), 20, 8);
  if (handlers == ((void *) 0))
  {
    goto block_2;
  }
  result = 0;
  if ((*((s32 (**)(void *)) (((u8 *) handlers) + 4)))(moby) == 0)
  {
    {
      return result;
    }
  }
  block_2:
  result = 1;

  return result;
}
