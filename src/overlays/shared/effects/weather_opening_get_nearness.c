/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

/* The squared distances of the places. */
extern f32 weather_opening_distances[];

/* How far x is on its way from one number to another, from 0 to 1. */
static __inline__ f32 part_of(f32 x, f32 from, f32 to) {
    x = (x - from) / (to - from);
    x = x > 1.0f ? 1.0f : x;
    return x < 0.0f ? 0.0f : x;
}

/* How near a place is: 1 up to a distance of 16, 0 from 64 on. */
f32 weather_opening_get_nearness(s32 index) {
    return 1.0f - part_of(sqrt_asm(weather_opening_distances[index]), 16.0f, 64.0f);
}
