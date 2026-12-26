#include "common.h"
#include "names/levels.h"

extern s32 proximity_link_spawn_beam_l06(u8 *object);

/* Copy 1.0f and the object's +0x18 float into the state block, refresh its +0x14 field when +0x10 is live, then request state 1 with type -1. */
void proximity_link_start(u8 *object)
{
  u8 *state = *((u8 **) (object + 0xAC));
  f32 new_var;
  *((f32 *) (state + 0x4)) = 1.0f;
  new_var = *((f32 *) (object - -0x18));
  *((s16 *) (state + 0x18)) = -1;
  *((f32 *) state) = new_var;
  if ((double) ((*((s32 *) (state + 0x10))) != (-1)))
  {
    *((s32 *) (state + 0x14)) = proximity_link_spawn_beam_l06(object);
  }
  moby_set_state_level(object, 1, -1);
}
