#include "common.h"
#include "names/game.h"

/* Returns a weapon's ammo from the inventory, with the weapon number limited to 0 to 31. */
s16 weapon_get_ammo(u8 *inventory, s32 weapon)
{
  s32 *new_var;
  if (weapon >= 0x20)
  {
    weapon = 0x1F;
  }
  if ((*(new_var = &weapon)) < 0)
  {
    weapon = 0;
  }
  return *((s16 *) ((inventory + (34 * ((*new_var) * 2))) + 0xA32));
}
