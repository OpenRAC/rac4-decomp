#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

f32 *moby_get_damage_vars_pal(s32);
/* Returns animation-like flags for a mode 3 moby while its mount has health: 0x28 in state 6,
   0x84 in state 8, else 0. */
s32 mounted_gun_get_anim_flags(void *moby)
{
  s32 base_flags;
  s32 flags;
  s32 none;
  u8 state;
  none = 0;
  if (!((*moby_get_damage_vars_pal(*((s32 *) (((s8 *) (*((void **) (((s8 *) moby) + 0xAC)))) + 0x1D8)))) <= 0.0f))
  {
    flags = 0;
    if ((*((u8 *) (((s8 *) moby) + 0x69))) == 3)
    {
      state = *((u8 *) (((s8 *) moby) + 0x20));
      if ((state ^ 6) != 0)
        base_flags = 0;
      else
        base_flags = 0x28;
      flags = ((state ^ 8) == 0) ? (base_flags | 0x84) : (base_flags);
    }
    return flags;
  }
  return none;
}
