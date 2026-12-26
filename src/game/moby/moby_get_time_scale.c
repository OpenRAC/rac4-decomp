#include "pal/object_parameter.h"
#include "names/game.h"

extern PalObjectParameter *moby_get_motion_vars(void *object);

/* Returns a moby's time scale, or 1 when none applies; 0 means frozen. */
f32 moby_get_time_scale(void *moby)
{
    PalObjectParameter *motion = moby_get_motion_vars(moby);
    f32 result = 1.0f;

    if (motion != NULL && (motion->flags & 0x20) != 0) {
        result = motion->value;
    }
    return result;
}
