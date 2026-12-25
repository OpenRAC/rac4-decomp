#include "dreadzone_station_target.h"

/* Returns 1 when the target is in state 3 or its health is zero or less. */
s32 func_L01_004E4E50(DreadzoneTarget *moby)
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
