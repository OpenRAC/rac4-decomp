#include "dreadzone_station_target.h"
#include "names/pal/levels.h"

/* Return the fraction of the target capacity that has been depleted. */
f32 station_target_get_damage_fraction(DreadzoneTarget *object)
{
    DreadzoneTargetVars *data = object->data;
    s32 inactive = station_target_is_destroyed(object);
    f32 result;

    if (inactive) {
        result = 1.0f;
    } else {
        result = 1.0f - data->value / (f32)data->capacity;
    }
    return result;
}
