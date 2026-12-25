#include "pal/object_parameter.h"

extern PalObjectParameter *func_004765F0(void *object);

/* Sets a moby's time scale `value` for `duration` frames when its flag 0x20 is set; with no
   duration the scale goes back to 1. Returns 0 without the record. */
s32 func_004889E0(void *moby, s32 duration, f32 value)
{
    PalObjectParameter *motion = func_004765F0(moby);

    if (motion == NULL) {
        return 0;
    }
    if ((motion->flags & 0x20) != 0 && duration > 0) {
        motion->dirty = 1;
        motion->duration = duration;
        motion->value = value;
    } else {
        motion->duration = 0;
        motion->value = 1.0f;
    }
    return 1;
}
