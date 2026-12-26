#include "common.h"
#include "names/levels.h"

extern s32 func_L00_006FF400(u8 *o, s32 i);

/* Returns whether the object check passes and the state at +0x25D4 is not 0x14. */
s64 hero_weapon_is_usable(u8 *p)
{
  s64 r = 0;
  s32 state;
  if (func_L00_006FF400(*((u8 **) (p + 0x26E4)), p[0x2F10]) != 0)
  {
    r = (state = (*((s32 *) (p + 0x25D4))) != 0x14);
  }
  return r;
}
