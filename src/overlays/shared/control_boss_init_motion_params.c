#include "common.h"
#include "names/levels.h"

// Initialise the 0x310..0x330 fields of the linked state block.
void control_boss_init_motion_params(u8 *object)
{
  u8 *state = *((u8 **) (object + 0xAC));
  *((f32 *) (state + 0x314)) = (*((f32 *) (state + 0x310)) = 0.00174532935f);
  *((f32 *) (state + 0x318)) = 0.104719765f;
  *((f32 *) (state + 0x31C)) = 0.1f;
  *((f32 *) (state + 0x320)) = 0.1f;
  *((f32 *) (state + 0x324)) = 6.00000048f;
  *((s32 *) (state + 0x330)) = 1;
}
