#include "pal/object_parameter.h"
#include "names/game.h"

extern PalObjectParameter *moby_get_motion_vars(void *object);

/* Sets a moby's time scale `value` for `duration` frames when its flag 0x20 is set; with no
   duration the scale goes back to 1. Returns 0 without the record. */
s32 moby_set_time_scale(void *moby, s32 duration, f32 value)
{
    PalObjectParameter *motion = moby_get_motion_vars(moby);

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
