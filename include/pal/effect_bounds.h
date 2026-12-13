#ifndef RAC4_PAL_EFFECT_BOUNDS_H
#define RAC4_PAL_EFFECT_BOUNDS_H

#include "vu0.h"

// True when any of the x, y, z lanes lies outside 2..1021.
static inline s32 effect_outside_bounds(vu0_q pos) {
    return vec_x(pos) < 2.0f || vec_x(pos) > 1021.0f || vec_y(pos) < 2.0f || vec_y(pos) > 1021.0f ||
           vec_z(pos) < 2.0f || vec_z(pos) > 1021.0f;
}

#endif
