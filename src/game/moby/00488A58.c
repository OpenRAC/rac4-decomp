#include "pal/object_parameter.h"

extern PalObjectParameter *func_004765F0(void *object);

/* Returns a moby's time scale, or 1 when none applies; 0 means frozen. */
f32 func_00488A58(void *moby)
{
    PalObjectParameter *motion = func_004765F0(moby);
    f32 result = 1.0f;

    if (motion != NULL && (motion->flags & 0x20) != 0) {
        result = motion->value;
    }
    return result;
}
