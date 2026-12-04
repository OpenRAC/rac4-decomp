#include "dreadzone_station_target.h"

s32 func_L01_004E4E50(DreadzoneTarget *object)
{
    u8 mode = object->mode;
    DreadzoneTargetVars *data = object->data;
    s32 result = 0;

    if (mode == 3) {
        result = 1;
    } else if (data->value <= 0.0f) {
        result = 1;
    }

    return result;
}
