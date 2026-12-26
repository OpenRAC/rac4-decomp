#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 rand_next_15_bits(void);

/* Returns a random angle in radians between -pi and pi. */
f32 rand_angle(void) {
    return (f32)(rand_next_15_bits() - 0x4000) * 3.1415927f * (1.0f / 16384.0f);
}
