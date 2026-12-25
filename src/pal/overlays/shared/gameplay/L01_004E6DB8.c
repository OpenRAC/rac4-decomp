#include "dreadzone_station_target.h"

/* Return the fraction of the target capacity that has been depleted. */
f32 func_L01_004E6DB8(DreadzoneTarget *object)
{
    DreadzoneTargetVars *data = object->data;
    s32 inactive = func_L01_004E4E50(object);
    f32 result;

    if (inactive) {
        result = 1.0f;
    } else {
        result = 1.0f - data->value / (f32)data->capacity;
    }
    return result;
}
