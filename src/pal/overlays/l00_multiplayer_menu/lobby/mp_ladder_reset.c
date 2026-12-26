#include "common.h"
#include "names/pal/levels.h"

void mp_ladder_clear_queues(s32 arg0, u8 *arg1);
/* Resets the ladder's state and empties both of its queues. */
void mp_ladder_reset(void *ladder)
{
  *((s32 *) (((s8 *) ladder) + 4)) = -1;
  *((s8 *) (((s8 *) ladder) + 8)) = 0;
  *((s8 *) (((s8 *) ladder) + 0x14)) = 0;
  *((s32 *) (((s8 *) ladder) + 0xC)) = -1;
  *((s32 *) (((s8 *) ladder) + 0x10)) = -1;
  mp_ladder_clear_queues(*((s32 *) (((s8 *) ladder) + 0x80)), ladder + 0x68);
}
