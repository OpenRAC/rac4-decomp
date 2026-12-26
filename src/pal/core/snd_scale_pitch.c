#include "common.h"
#include "names/pal/core.h"

/* Scale the low word of the product using signed division. */
s32 snd_scale_pitch(s32 value)
{
    return (s32)(value * 1524U) / 741;
}
