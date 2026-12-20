#ifndef PAL_STATION_EFFECT_TIMERS_H
#define PAL_STATION_EFFECT_TIMERS_H

#include "common.h"

/* In level 01, 004E6560 and 004E6B38 clear four entries at 00222B60.
 * The local player method at +0x4C reads the slot byte at +0x2FEA. */
extern f32 D_00222B60[4];

#endif
