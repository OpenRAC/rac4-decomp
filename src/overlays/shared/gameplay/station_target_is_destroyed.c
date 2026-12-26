#include "dreadzone_station_target.h"
#include "names/levels.h"

/* Returns 1 when the target is in state 3 or its health is zero or less. */
s32 station_target_is_destroyed(DreadzoneTarget *moby)
{
    u8 mode = moby->mode;
    DreadzoneTargetVars *vars = moby->data;
    s32 result = 0;

    if (mode == 3) {
        result = 1;
    } else if (vars->value <= 0.0f) {
        result = 1;
    }

    return result;
}
