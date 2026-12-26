#include "common.h"
#include "names/pal/levels.h"

/* Resets the player lookup: clears the pending flags and empties the 20-slot request table. */
void mp_player_lookup_reset(void *lookup)
{
  s32 i;
  s8 *temp_v0;
  void *var_v1;
  u32 rac4_address_0;
  *((s32 *) (((s8 *) lookup) + 0x1E4)) = 1;
  var_v1 = lookup + 0x24C;
  *((s8 *) (((s8 *) lookup) + 0)) = 0;
  i = 0;
  *((s8 *) (((s8 *) lookup) + 0x14C)) = 0;
  *((s8 *) (((s8 *) lookup) + 0x1C0)) = 0;
  do
  {
    rac4_address_0 = ((u32) lookup) + ((u32) 0x238);
    temp_v0 = (s8 *) (rac4_address_0 + ((u32) i));
    *((s32 *) (((s8 *) var_v1) + (-0x64))) = -1;
    *((s32 *) (((s8 *) var_v1) + 0)) = 0;
    i += 1;
    *temp_v0 = 0;
    var_v1 += 4;
  }
  while (i < 0x14);
}
