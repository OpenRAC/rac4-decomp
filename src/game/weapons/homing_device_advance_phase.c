#include "common.h"
#include "names/game.h"

/* Advance a value and wrap it by one at either signed unit boundary. */
void homing_device_advance_phase(f32 *p, f32 x)
{
    f32 result = *p + x;
    *p = result;
    if (result >= 1.0f)
        *p = result - 1.0f;
    else if (result <= -1.0f)
        *p = result + 1.0f;
}
