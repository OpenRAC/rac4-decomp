#include "common.h"
#include "names/game.h"

/* Returns a weapon's experience from the inventory. */
s32 weapon_get_experience(u8 *inventory, s32 weapon)
{
  s32 *new_var;
  if (weapon >= 0x20)
  {
    weapon = 0x1F;
  }
  new_var = &weapon;
  if ((*new_var) < 0)
  {
    weapon = 0;
  }
  return *((s32 *) ((inventory + (weapon * 0x44)) + 0xA34));
}
